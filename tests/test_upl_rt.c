#include "../compiler/runtime/upl_rt.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>

int main(void) {
    if (upl_rt_abi_version() != UPL_RT_ABI_VERSION) return 1;

    /* 1. 64-byte hardware-aligned arena */
    UplRtArena *a = upl_rt_arena_create(1024);
    if (!a) return 2;
    void *p = upl_rt_arena_alloc(a, 128, 64);
    if (!p || ((uintptr_t)p % 64u) != 0u) return 3;
    memset(p, 0x5A, 128);
    if (!upl_rt_arena_reset(a)) return 4;
    if (!upl_rt_arena_destroy(a)) return 5;

    /* 2. 3-way split-key (tables 2, 6, 8) + fail-closed tamper detection */
    UplRtKeyTriad tr;
    uint32_t sample_key = 0x13579BDFu; /* demo test value only, not a real secret */
    uint32_t out_key = 0u;
    if (!upl_rt_key_split3(sample_key, 0xA1B2C3D4u, 0x55667788u, &tr)) return 6;
    if (!upl_rt_key_join3_verified(&tr, &out_key) || out_key != sample_key) return 7;

    /* Tamper slot_t2 -> must fail closed */
    UplRtKeyTriad bad = tr;
    bad.slot_t2 ^= 1u;
    if (upl_rt_key_join3_verified(&bad, &out_key) || out_key != 0u) return 8;

    /* Tamper slot_t6 -> must fail closed */
    bad = tr;
    bad.slot_t6 ^= 0x80000000u;
    if (upl_rt_key_join3_verified(&bad, &out_key) || out_key != 0u) return 9;

    /* Tamper slot_t8 -> must fail closed */
    bad = tr;
    bad.slot_t8 ^= 0x00000100u;
    if (upl_rt_key_join3_verified(&bad, &out_key) || out_key != 0u) return 10;

    upl_rt_secure_zero(&out_key, sizeof(out_key));

    /* 3. Optional transparent guard policy: FAIL_CLOSED vs opt-in HONEYPOT */
    UplRtArena *real_ar = upl_rt_arena_create(256);
    UplRtArena *decoy_ar = upl_rt_arena_create(256);
    UplRtArena *active = NULL;
    UplRtGuardStats st;
    memset(&st, 0, sizeof(st));
    if (!real_ar || !decoy_ar) return 11;

    /* Valid triad -> routes to real_ar */
    if (!upl_rt_key_join3_guarded(&tr, UPL_RT_POLICY_HONEYPOT, real_ar, decoy_ar, &active, &out_key, &st)) return 12;
    if (active != real_ar || out_key != sample_key || st.tamper_events != 0) return 13;

    /* Tampered triad + FAIL_CLOSED -> active=NULL, out_key=0 */
    bad = tr; bad.slot_t2 ^= 1u;
    if (upl_rt_key_join3_guarded(&bad, UPL_RT_POLICY_FAIL_CLOSED, real_ar, decoy_ar, &active, &out_key, &st)) return 14;
    if (active != NULL || out_key != 0u || st.tamper_events != 1 || st.decoy_redirects != 0) return 15;

    /* Tampered triad + opt-in HONEYPOT -> diverted to decoy_ar, real_ar never exposed */
    if (upl_rt_key_join3_guarded(&bad, UPL_RT_POLICY_HONEYPOT, real_ar, decoy_ar, &active, &out_key, &st)) return 16;
    if (active != decoy_ar || active == real_ar || out_key != 0u || st.tamper_events != 2 || st.decoy_redirects != 1) return 17;

    upl_rt_arena_destroy(real_ar);
    upl_rt_arena_destroy(decoy_ar);
    upl_rt_secure_zero(&out_key, sizeof(out_key));

    printf("[PASS] upl_rt C99 static test OK | ABI=v%u | 64B aligned | 3-way triad + optional honeypot policy\n",
           upl_rt_abi_version());
    return 0;
}

