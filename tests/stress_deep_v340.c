#include "../compiler/runtime/upl_rt.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>

static uint32_t xorshift32(uint32_t *state) {
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

int main(void) {
    uint32_t rng = 0xC0FFEE42u;

    /* 1. 5,000,000 alloc + poison + reset + zero-init + 64B alignment cycles */
    UplRtArena *a = upl_rt_arena_create(512);
    if (!a) return 1;
    const uint64_t CYCLES = 5000000ULL;
    for (uint64_t i = 0; i < CYCLES; ++i) {
        uint8_t *p1 = (uint8_t *)upl_rt_arena_alloc(a, 17, 1);
        uint64_t mark = upl_rt_arena_mark(a);
        uint8_t *p2 = (uint8_t *)upl_rt_arena_alloc(a, 64, 64);
        if (!p1 || !p2) return 2;
        if (((uintptr_t)p2 % 64u) != 0u) return 3;
        if (p1[0] != 0 || p1[16] != 0 || p2[0] != 0 || p2[31] != 0 || p2[63] != 0) return 4;
        if ((uintptr_t)(p1 + 17) > (uintptr_t)p2) return 5; /* overlap check */
        p1[0] = 0xA5; p1[16] = 0x5A;
        p2[0] = 0xFF; p2[31] = 0xEE; p2[63] = 0xDD;
        if (!upl_rt_arena_restore(a, mark)) return 6;
        if (upl_rt_arena_used(a) != 17u) return 7;
        if (!upl_rt_arena_reset(a)) return 8;
        if (upl_rt_arena_used(a) != 0u) return 9;
    }
    if (upl_rt_arena_peak(a) != 128u) {
        printf("[FAIL] Unexpected peak=%llu (expected 128)\n", (unsigned long long)upl_rt_arena_peak(a));
        return 10;
    }
    upl_rt_arena_destroy(a);

    /* 2. 2,000 full create/alloc/destroy lifecycle cycles across odd & large sizes */
    const uint64_t sizes[6] = { 1, 63, 64, 65, 4096, 65536 };
    for (int c = 0; c < 2000; ++c) {
        uint64_t cap = sizes[c % 6];
        UplRtArena *tmp = upl_rt_arena_create(cap);
        if (!tmp) return 11;
        uint64_t al = (cap >= 64) ? 64 : 1;
        void *p = upl_rt_arena_alloc(tmp, cap, al);
        if (!p) return 12;
        if (al == 64 && (((uintptr_t)p % 64u) != 0u)) return 13;
        if (upl_rt_arena_alloc(tmp, 1, 1) != NULL) return 14; /* must be full */
        if (!upl_rt_arena_destroy(tmp)) return 15;
    }

    /* 3. 100,000 triad tests + exhaustive 128-bit single-bit flip tamper check on edge keys */
    const uint32_t edge_keys[8] = {
        0x00000000u, 0x00000001u, 0xFFFFFFFFu, 0x80000000u,
        0x7FFFFFFFu, 0xAAAAAAAAu, 0x55555555u, 0x13579BDFu
    };
    UplRtKeyTriad tr;
    uint32_t out = 0;
    for (int i = 0; i < 8; ++i) {
        uint32_t m2 = xorshift32(&rng);
        uint32_t m6 = xorshift32(&rng);
        if (!upl_rt_key_split3(edge_keys[i], m2, m6, &tr)) return 20;
        if (!upl_rt_key_join3_verified(&tr, &out) || out != edge_keys[i]) return 21;
        for (uint32_t bit = 0; bit < 32; ++bit) {
            uint32_t mask = 1u << bit;
            UplRtKeyTriad bad;
            bad = tr; bad.slot_t2 ^= mask;
            if (upl_rt_key_join3_verified(&bad, &out) || out != 0u) return 22;
            bad = tr; bad.slot_t6 ^= mask;
            if (upl_rt_key_join3_verified(&bad, &out) || out != 0u) return 23;
            bad = tr; bad.slot_t8 ^= mask;
            if (upl_rt_key_join3_verified(&bad, &out) || out != 0u) return 24;
            bad = tr; bad.verify_tag ^= mask;
            if (upl_rt_key_join3_verified(&bad, &out) || out != 0u) return 25;
        }
    }
    for (int i = 0; i < 100000; ++i) {
        uint32_t k = xorshift32(&rng);
        uint32_t m2 = xorshift32(&rng);
        uint32_t m6 = xorshift32(&rng);
        if (!upl_rt_key_split3(k, m2, m6, &tr)) return 26;
        if (!upl_rt_key_join3_verified(&tr, &out) || out != k) return 27;
        /* Flip one pseudo-random bit in one slot */
        uint32_t bit = 1u << (i & 31);
        int which = i & 3;
        if (which == 0) tr.slot_t2 ^= bit;
        else if (which == 1) tr.slot_t6 ^= bit;
        else if (which == 2) tr.slot_t8 ^= bit;
        else tr.verify_tag ^= bit;
        if (upl_rt_key_join3_verified(&tr, &out) || out != 0u) return 28;
    }

    printf("[PASS] DEEP STRESS OK | 5,000,000 arena cycles (peak=128 B, 64B hw, zero-init) | 2,000 lifecycles | 101,024 triad flips blocked (0 leaks, 0 collisions)\n");
    return 0;
}

