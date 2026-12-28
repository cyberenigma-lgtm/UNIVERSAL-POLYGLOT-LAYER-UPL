#include "../compiler/runtime/upl_rt.h"
#include <stdio.h>
#include <stdint.h>
#include <pthread.h>
#include <time.h>

#define MAX_THREADS 16
#define OPS_PER_THREAD 1000000

typedef struct {
    int id;
    uint64_t sink;
} WorkerArg;

static void *worker_fn(void *arg) {
    WorkerArg *w = (WorkerArg *)arg;
    UplRtArena *a = upl_rt_arena_create(256);
    if (!a) return NULL;
    uint64_t acc = 0;
    for (int i = 0; i < OPS_PER_THREAD; ++i) {
        void *p = upl_rt_arena_alloc(a, 64, 64);
        acc += (uint64_t)(uintptr_t)p & 0x3Fu; /* always 0 (64B hw aligned) */
        upl_rt_arena_reset(a);
    }
    upl_rt_arena_destroy(a);
    w->sink = acc;
    return NULL;
}

static double wall_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1000000.0;
}

int main(void) {
    const int counts[4] = { 1, 4, 8, 16 };
    printf("============================================================\n");
    printf("UPL+ MULTI-ARENA ZERO-LOCK SCALING (64B hw aligned, 1M/thr)\n");
    printf("============================================================\n");
    for (int c = 0; c < 4; ++c) {
        int nt = counts[c];
        pthread_t th[MAX_THREADS];
        WorkerArg args[MAX_THREADS];
        double t0 = wall_ms();
        for (int i = 0; i < nt; ++i) {
            args[i].id = i;
            args[i].sink = 0;
            pthread_create(&th[i], NULL, worker_fn, &args[i]);
        }
        uint64_t bad = 0;
        for (int i = 0; i < nt; ++i) {
            pthread_join(th[i], NULL);
            bad += args[i].sink;
        }
        double ms = wall_ms() - t0;
        double total_ops = (double)nt * (double)OPS_PER_THREAD;
        double mops = total_ops / (ms * 1000.0);
        printf("%2d threads | %8.2f ms | %6.1f M ops/s | align_err=%llu\n",
               nt, ms, mops, (unsigned long long)bad);
    }
    printf("============================================================\n");
    return 0;
}

