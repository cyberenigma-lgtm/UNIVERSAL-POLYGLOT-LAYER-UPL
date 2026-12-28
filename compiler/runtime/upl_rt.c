/* ============================================================================
 * UPL+ Runtime & Plugin C ABI Implementation (compiler/runtime/upl_rt.c)
 * Author: Jose Manuel Moreno (Noxferion)
 * License: Apache-2.0 (Open Core)
 * ============================================================================ */

#include "upl_rt.h"

#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#include <malloc.h>
#include <windows.h>
#elif defined(__unix__) || defined(__APPLE__) || defined(__linux__)
#include <unistd.h>
#endif

struct UplRtArena {
    uint8_t *base;
    size_t   capacity;
    size_t   offset;
    size_t   peak;
    uint64_t resets;
};

static void *os_aligned_alloc64(size_t size) {
#if defined(_WIN32)
    return _aligned_malloc(size, UPL_RT_BASE_ALIGN);
#elif defined(__unix__) || defined(__APPLE__) || defined(__linux__)
    void *raw = NULL;
    if (posix_memalign(&raw, UPL_RT_BASE_ALIGN, size) != 0) {
        return NULL;
    }
    return raw;
#else
    return malloc(size);
#endif
}

static void os_aligned_free64(void *ptr) {
    if (!ptr) return;
#if defined(_WIN32)
    _aligned_free(ptr);
#else
    free(ptr);
#endif
}

static size_t align_up_checked(size_t value, size_t alignment) {
    if (alignment == 0) alignment = 8;
    if ((alignment & (alignment - 1)) != 0) {
        size_t pow2 = 1;
        while (pow2 < alignment) {
            if (pow2 > (SIZE_MAX >> 1)) return SIZE_MAX;
            pow2 <<= 1;
        }
        alignment = pow2;
    }
    if (alignment > (SIZE_MAX >> 1) + 1) return SIZE_MAX;
    size_t mask = alignment - 1;
    if (value > SIZE_MAX - mask) return SIZE_MAX;
    return (value + mask) & ~mask;
}

static uint32_t tag_fnv1a_3way(uint32_t t2, uint32_t t6, uint32_t t8, uint32_t joined) {
    uint32_t h = 2166136261u;
    uint32_t words[4];
    words[0] = t2;
    words[1] = t6;
    words[2] = t8;
    words[3] = joined;
    for (size_t i = 0; i < 4; ++i) {
        uint32_t w = words[i];
        for (size_t b = 0; b < 4; ++b) {
            h ^= (w >> (b * 8)) & 0xFFu;
            h *= 16777619u;
        }
    }
    return h;
}

static uint32_t ct_eq_u32(uint32_t a, uint32_t b) {
    uint32_t diff = a ^ b;
    diff |= diff >> 16;
    diff |= diff >> 8;
    diff |= diff >> 4;
    diff |= diff >> 2;
    diff |= diff >> 1;
    return (diff & 1u) ^ 1u;
}

UPL_RT_API uint32_t upl_rt_abi_version(void) {
    return UPL_RT_ABI_VERSION;
}

UPL_RT_API UplRtArena *upl_rt_arena_create(uint64_t capacity_bytes) {
    if (capacity_bytes == 0 || capacity_bytes > (uint64_t)SIZE_MAX) return NULL;
    UplRtArena *a = (UplRtArena *)calloc(1, sizeof(UplRtArena));
    if (!a) return NULL;
    a->base = (uint8_t *)os_aligned_alloc64((size_t)capacity_bytes);
    if (!a->base) {
        free(a);
        return NULL;
    }
    a->capacity = (size_t)capacity_bytes;
    a->offset = 0;
    a->peak = 0;
    a->resets = 0;
    return a;
}

UPL_RT_API void *upl_rt_arena_alloc(UplRtArena *a, uint64_t size_bytes, uint64_t alignment) {
    if (!a || !a->base || size_bytes == 0) return NULL;
    if (alignment > (uint64_t)a->capacity || size_bytes > (uint64_t)a->capacity) return NULL;
    size_t aligned = align_up_checked(a->offset, (size_t)alignment);
    size_t size = (size_t)size_bytes;
    if (aligned == SIZE_MAX || aligned > a->capacity || size > a->capacity - aligned) {
        return NULL;
    }
    uint8_t *out = a->base + aligned;
    memset(out, 0, size);
    a->offset = aligned + size;
    if (a->offset > a->peak) a->peak = a->offset;
    return (void *)out;
}

UPL_RT_API uint64_t upl_rt_arena_mark(const UplRtArena *a) {
    return a ? (uint64_t)a->offset : 0;
}

UPL_RT_API bool upl_rt_arena_restore(UplRtArena *a, uint64_t mark) {
    if (!a || mark > (uint64_t)a->offset) return false;
    a->offset = (size_t)mark;
    return true;
}

UPL_RT_API bool upl_rt_arena_reset(UplRtArena *a) {
    if (!a) return false;
    a->offset = 0;
    a->resets++;
    return true;
}

UPL_RT_API uint64_t upl_rt_arena_used(const UplRtArena *a) {
    return a ? (uint64_t)a->offset : 0;
}

UPL_RT_API uint64_t upl_rt_arena_capacity(const UplRtArena *a) {
    return a ? (uint64_t)a->capacity : 0;
}

UPL_RT_API uint64_t upl_rt_arena_peak(const UplRtArena *a) {
    return a ? (uint64_t)a->peak : 0;
}

UPL_RT_API bool upl_rt_arena_destroy(UplRtArena *a) {
    if (!a) return false;
    if (a->base) {
        upl_rt_secure_zero(a->base, a->peak);
        os_aligned_free64(a->base);
        a->base = NULL;
    }
    free(a);
    return true;
}

UPL_RT_API void upl_rt_secure_zero(void *ptr, size_t len) {
    if (!ptr || len == 0) return;
    volatile uint8_t *vp = (volatile uint8_t *)ptr;
    for (size_t i = 0; i < len; ++i) {
        vp[i] = 0u;
    }
}

UPL_RT_API bool upl_rt_key_split3(uint32_t key, uint32_t mask_t2, uint32_t mask_t6, UplRtKeyTriad *out) {
    if (!out) return false;
    uint32_t t8 = key ^ mask_t2 ^ mask_t6;
    out->slot_t2 = mask_t2;
    out->slot_t6 = mask_t6;
    out->slot_t8 = t8;
    out->verify_tag = tag_fnv1a_3way(mask_t2, mask_t6, t8, key);
    return true;
}

UPL_RT_API bool upl_rt_key_join3_verified(const UplRtKeyTriad *triad, uint32_t *out_key) {
    if (!triad || !out_key) return false;
    uint32_t joined = triad->slot_t2 ^ triad->slot_t6 ^ triad->slot_t8;
    uint32_t expected = tag_fnv1a_3way(triad->slot_t2, triad->slot_t6, triad->slot_t8, joined);
    uint32_t ok = ct_eq_u32(expected, triad->verify_tag);
    if (!ok) {
        upl_rt_secure_zero(&joined, sizeof(joined));
        *out_key = 0u;
        return false;
    }
    *out_key = joined;
    upl_rt_secure_zero(&joined, sizeof(joined));
    return true;
}

UPL_RT_API bool upl_rt_key_join3_guarded(const UplRtKeyTriad *triad,
                                         UplRtTamperPolicy policy,
                                         UplRtArena *real_arena,
                                         UplRtArena *decoy_arena,
                                         UplRtArena **out_active_arena,
                                         uint32_t *out_key,
                                         UplRtGuardStats *stats) {
    if (stats) stats->total_checks++;
    if (out_active_arena) *out_active_arena = NULL;
    if (out_key) *out_key = 0u;

    if (!triad || !out_key) {
        if (stats) {
            stats->tamper_events++;
            stats->last_reason = 1u;
        }
        if (policy == UPL_RT_POLICY_HONEYPOT && decoy_arena && out_active_arena) {
            *out_active_arena = decoy_arena;
            if (stats) stats->decoy_redirects++;
        }
        return false;
    }

    uint32_t joined = 0u;
    if (upl_rt_key_join3_verified(triad, &joined)) {
        *out_key = joined;
        upl_rt_secure_zero(&joined, sizeof(joined));
        if (out_active_arena) *out_active_arena = real_arena;
        if (stats) stats->last_reason = 0u;
        return true;
    }

    upl_rt_secure_zero(&joined, sizeof(joined));
    if (stats) {
        stats->tamper_events++;
        stats->last_reason = 2u;
    }
    if (policy == UPL_RT_POLICY_HONEYPOT && decoy_arena && out_active_arena) {
        *out_active_arena = decoy_arena;
        if (stats) stats->decoy_redirects++;
    }
    return false;
}

UPL_RT_API uint32_t upl_rt_detect_threads(void) {
#if defined(_WIN32)
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    return (si.dwNumberOfProcessors > 0u) ? (uint32_t)si.dwNumberOfProcessors : 1u;
#elif defined(__unix__) || defined(__APPLE__) || defined(__linux__)
    long n = sysconf(_SC_NPROCESSORS_ONLN);
    return (n > 0) ? (uint32_t)n : 1u;
#else
    return 1u;
#endif
}

UPL_RT_API uint32_t upl_rt_safe_thread_budget(uint32_t reserve_threads, uint32_t max_cap) {
    uint32_t total = upl_rt_detect_threads();
    uint32_t budget = (total > reserve_threads) ? (total - reserve_threads) : 1u;
    if (max_cap > 0u && budget > max_cap) {
        budget = max_cap;
    }
    return (budget > 0u) ? budget : 1u;
}

