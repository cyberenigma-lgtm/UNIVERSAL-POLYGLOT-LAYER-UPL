#include "../compiler/runtime/upl_rt.h"
#include <stdio.h>
#include <stdint.h>
#include <time.h>

static double now_ms(void) {
    return (double)clock() * 1000.0 / (double)CLOCKS_PER_SEC;
}

static uint32_t xorshift32(uint32_t *state) {
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

int main(void) {
    const int multipliers[7] = { 2, 5, 10, 20, 35, 50, 75 };
    const uint64_t BASE_ARENA = 100000ULL;
    const uint64_t BASE_TRIAD = 10000ULL;
    uint32_t rng = 0x9E3779B9u;

    UplRtArena *a = upl_rt_arena_create(512);
    if (!a) return 1;

    printf("==========================================================================\n");
    printf("UPL+ v3.4.0 RAMP STRESS LADDER (x2 -> x75)\n");
    printf("==========================================================================\n");
    printf("Phase | Arena Cycles | Triad Flips | Arena ms |  M/s  | Peak B | Status\n");
    printf("------+--------------+-------------+----------+-------+--------+----------\n");

    for (int s = 0; s < 7; ++s) {
        int mult = multipliers[s];
        uint64_t n_arena = BASE_ARENA * (uint64_t)mult;
        uint64_t n_triad = BASE_TRIAD * (uint64_t)mult;

        double t0 = now_ms();
        for (uint64_t i = 0; i < n_arena; ++i) {
            uint8_t *p1 = (uint8_t *)upl_rt_arena_alloc(a, 17, 1);
            uint64_t mark = upl_rt_arena_mark(a);
            uint8_t *p2 = (uint8_t *)upl_rt_arena_alloc(a, 64, 64);
            if (!p1 || !p2 || (((uintptr_t)p2 % 64u) != 0u)) return 2;
            if (p1[0] != 0 || p2[0] != 0 || p2[63] != 0) return 3;
            if ((uintptr_t)(p1 + 17) > (uintptr_t)p2) return 4;
            p1[0] = 0xA5; p2[0] = 0xFF; p2[63] = 0xDD;
            if (!upl_rt_arena_restore(a, mark)) return 5;
            if (!upl_rt_arena_reset(a)) return 6;
        }
        double ms_arena = now_ms() - t0;
        uint64_t peak = upl_rt_arena_peak(a);
        if (peak != 128u) return 7;

        UplRtKeyTriad tr;
        uint32_t out = 0;
        for (uint64_t i = 0; i < n_triad; ++i) {
            uint32_t k = xorshift32(&rng);
            uint32_t m2 = xorshift32(&rng);
            uint32_t m6 = xorshift32(&rng);
            if (!upl_rt_key_split3(k, m2, m6, &tr)) return 8;
            if (!upl_rt_key_join3_verified(&tr, &out) || out != k) return 9;
            uint32_t bit = 1u << (i & 31u);
            switch (i & 3u) {
                case 0: tr.slot_t2 ^= bit; break;
                case 1: tr.slot_t6 ^= bit; break;
                case 2: tr.slot_t8 ^= bit; break;
                default: tr.verify_tag ^= bit; break;
            }
            if (upl_rt_key_join3_verified(&tr, &out) || out != 0u) return 10;
        }

        double mops = (ms_arena > 0.01) ? ((double)n_arena / (ms_arena * 1000.0)) : 0.0;
        printf(" x%-3d | %12llu | %11llu | %8.2f | %5.1f | %6llu | PASS\n",
               mult,
               (unsigned long long)n_arena,
               (unsigned long long)n_triad,
               ms_arena,
               mops,
               (unsigned long long)peak);
    }

    upl_rt_arena_destroy(a);
    printf("==========================================================================\n");
    printf("[PASS] RAMP x2 -> x75 COMPLETE | 0 alignment slips | 0 leaks | 0 tamper misses\n");
    return 0;
}

