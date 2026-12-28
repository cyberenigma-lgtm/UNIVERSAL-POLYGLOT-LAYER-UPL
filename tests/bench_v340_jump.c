#include "../compiler/runtime/upl_rt.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include <time.h>
static double now_ms(void) {
    return (double)clock() * 1000.0 / (double)CLOCKS_PER_SEC;
}

int main(void) {
    const int ITERS = 1000000;
    volatile uint64_t sink = 0;

    /* 1. Classic malloc + free (64-byte chunk) */
    double t0 = now_ms();
    for (int i = 0; i < ITERS; ++i) {
        void *p = calloc(1, 64);
        sink += (uint64_t)(uintptr_t)p;
        free(p);
    }
    double ms_malloc = now_ms() - t0;

    /* 2. New UPL+ v3.4.0 hardware-aligned linear arena (64B) + O(1) reset */
    UplRtArena *a = upl_rt_arena_create(256);
    double t1 = now_ms();
    for (int i = 0; i < ITERS; ++i) {
        void *p = upl_rt_arena_alloc(a, 64, 64);
        sink += (uint64_t)(uintptr_t)p;
        upl_rt_arena_reset(a);
    }
    double ms_arena = now_ms() - t1;
    upl_rt_arena_destroy(a);

    /* 3. 3-way verified key join (tables 2, 6, 8) */
    UplRtKeyTriad tr;
    upl_rt_key_split3(0x13579BDFu, 0xA1B2C3D4u, 0x55667788u, &tr);
    uint32_t out_key = 0;
    double t2 = now_ms();
    for (int i = 0; i < ITERS; ++i) {
        upl_rt_key_join3_verified(&tr, &out_key);
        sink += out_key;
    }
    double ms_triad = now_ms() - t2;

    double speedup = ms_malloc / (ms_arena > 0.001 ? ms_arena : 0.001);
    printf("============================================================\n");
    printf("UPL+ v3.4.0 REAL SILICON BENCHMARK (1,000,000 ops each)\n");
    printf("============================================================\n");
    printf("calloc(64) + free      : %7.2f ms (%.1f M ops/s)\n", ms_malloc, (double)ITERS / (ms_malloc * 1000.0));
    printf("upl_rt_arena(64B)+reset: %7.2f ms (%.1f M ops/s)  -> %.2fx FASTER\n",
           ms_arena, (double)ITERS / (ms_arena * 1000.0), speedup);
    printf("triad_verify (t2,t6,t8): %7.2f ms (%.1f M ops/s)\n", ms_triad, (double)ITERS / (ms_triad * 1000.0));
    printf("============================================================\n");
    (void)sink;
    return 0;
}
