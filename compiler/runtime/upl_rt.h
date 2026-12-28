/* ============================================================================
 * UPL+ Runtime & Plugin C ABI (compiler/runtime/upl_rt.h)
 * Author: Jose Manuel Moreno (Noxferion)
 * License: Apache-2.0 (Open Core interface)
 * ============================================================================
 * Stable public C ABI for:
 *   1. Cross-platform 64-byte hardware-aligned linear arena (upl_rt_arena_*)
 *   2. Secure memory wipe (upl_rt_secure_zero)
 *   3. 3-way split-key verification helper (tables 2, 6, 8) with constant-time
 *      integrity check (fail-closed: if any share is altered, returns false)
 *   4. Universal plugin ABI (upl_plugin_abi) for connecting external runtimes
 *      or proprietary engines (e.g. NeuroCOBOL, Pascal, Fortran, Python, Ruby)
 *      via .dll / .so / .dylib without exposing internals or bloating uplc.
 * ============================================================================ */

#ifndef UPL_RT_H
#define UPL_RT_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#if defined(_WIN32)
  #if defined(UPL_RT_BUILD_DLL)
    #define UPL_RT_API __declspec(dllexport)
  #else
    #define UPL_RT_API
  #endif
#else
  #if defined(__GNUC__) || defined(__clang__)
    #define UPL_RT_API __attribute__((visibility("default")))
  #else
    #define UPL_RT_API
  #endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define UPL_RT_ABI_VERSION 1u
#define UPL_RT_BASE_ALIGN  64u

/* 1. Hardware-aligned linear arena API */
typedef struct UplRtArena UplRtArena;

UPL_RT_API uint32_t    upl_rt_abi_version(void);
UPL_RT_API UplRtArena *upl_rt_arena_create(uint64_t capacity_bytes);
UPL_RT_API void       *upl_rt_arena_alloc(UplRtArena *a, uint64_t size_bytes, uint64_t alignment);
UPL_RT_API uint64_t    upl_rt_arena_mark(const UplRtArena *a);
UPL_RT_API bool        upl_rt_arena_restore(UplRtArena *a, uint64_t mark);
UPL_RT_API bool        upl_rt_arena_reset(UplRtArena *a);
UPL_RT_API uint64_t    upl_rt_arena_used(const UplRtArena *a);
UPL_RT_API uint64_t    upl_rt_arena_capacity(const UplRtArena *a);
UPL_RT_API uint64_t    upl_rt_arena_peak(const UplRtArena *a);
UPL_RT_API bool        upl_rt_arena_destroy(UplRtArena *a);

/* 2. Compiler-resistant memory wipe */
UPL_RT_API void        upl_rt_secure_zero(void *ptr, size_t len);

/* 3. 3-way split-key (tables 2, 6, 8) with fail-closed integrity tag.
 *    Note: Obfuscation / tamper-detection helper (not a substitute for
 *    authenticated encryption such as AES-256-GCM or ChaCha20-Poly1305). */
typedef struct {
    uint32_t slot_t2;
    uint32_t slot_t6;
    uint32_t slot_t8;
    uint32_t verify_tag;
} UplRtKeyTriad;

UPL_RT_API bool upl_rt_key_split3(uint32_t key, uint32_t mask_t2, uint32_t mask_t6, UplRtKeyTriad *out);
UPL_RT_API bool upl_rt_key_join3_verified(const UplRtKeyTriad *triad, uint32_t *out_key);

/* Optional, transparent tamper policy (default: FAIL_CLOSED) */
typedef enum {
    UPL_RT_POLICY_FAIL_CLOSED = 0,
    UPL_RT_POLICY_HONEYPOT    = 1
} UplRtTamperPolicy;

typedef struct {
    uint64_t total_checks;
    uint64_t tamper_events;
    uint64_t decoy_redirects;
    uint32_t last_reason; /* 0=none, 1=null_arg, 2=triad_mismatch */
} UplRtGuardStats;

UPL_RT_API bool upl_rt_key_join3_guarded(const UplRtKeyTriad *triad,
                                         UplRtTamperPolicy policy,
                                         UplRtArena *real_arena,
                                         UplRtArena *decoy_arena,
                                         UplRtArena **out_active_arena,
                                         uint32_t *out_key,
                                         UplRtGuardStats *stats);

/* 5. Host-safe thread budget detector (reserves headroom for host OS) */
UPL_RT_API uint32_t upl_rt_detect_threads(void);
UPL_RT_API uint32_t upl_rt_safe_thread_budget(uint32_t reserve_threads, uint32_t max_cap);

/* 4. Universal plugin C ABI contract (black-box .dll / .so / .dylib modules) */
typedef int32_t (*UplPluginInitFn)(UplRtArena *shared_arena, const UplRtKeyTriad *optional_auth);
typedef int32_t (*UplPluginEvalFn)(UplRtArena *shared_arena, const char *input, uint32_t input_len,
                                   char *output, uint32_t output_cap, uint32_t *output_len);
typedef void    (*UplPluginFreeFn)(void);

typedef struct {
    uint32_t        abi_version;
    const char     *name;
    UplPluginInitFn init;
    UplPluginEvalFn eval;
    UplPluginFreeFn shutdown;
} UplPluginDescriptor;

#ifdef __cplusplus
}
#endif

#endif /* UPL_RT_H */

