/*
 * Licensed under the MIT License.
 * UPL+ Zero-Source-Modification WebAssembly Slab Capsule for .NET 8 / 9 / 10 (Issue #136152)
 *
 * Drop-in app-level workaround for Blazor / Uno Platform / Avalonia browser-wasm workloads.
 * Requires ZERO changes to dotnet/runtime (libmonosgen-2.0.a).
 *
 * Usage in .csproj:
 *   <ItemGroup>
 *     <NativeFileReference Include="upl_wasm_slab_capsule.c" />
 *   </ItemGroup>
 *   <PropertyGroup>
 *     <EmccExtraLDFlags>$(EmccExtraLDFlags) -Wl,--wrap=posix_memalign -Wl,--wrap=free -Wl,--wrap=realloc -Wl,--wrap=malloc_usable_size</EmccExtraLDFlags>
 *   </PropertyGroup>
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define UPL_WASM_PAGE_SIZE 16384u
#define UPL_WASM_SLAB_PAGES 32u
#define UPL_WASM_SLAB_SIZE ((size_t)UPL_WASM_PAGE_SIZE * UPL_WASM_SLAB_PAGES)
#define UPL_SLAB_DETACHED (1ULL << 32)
#define UPL_SLAB_BUSY (1ULL << 33)

extern int __real_posix_memalign(void **memptr, size_t alignment, size_t size);
extern void __real_free(void *ptr);
extern void *__real_realloc(void *ptr, size_t size);
extern size_t __real_malloc_usable_size(void *ptr);

typedef struct UplWasmSlab {
    uintptr_t base;
    uint64_t state;
    struct UplWasmSlab *next;
} UplWasmSlab;

static UplWasmSlab *g_upl_slab_head = NULL;

#if defined(__EMSCRIPTEN_PTHREADS__) || defined(_REENTRANT)
#define UPL_LOAD(p) __atomic_load_n((p), __ATOMIC_ACQUIRE)
#define UPL_STORE(p, v) __atomic_store_n((p), (v), __ATOMIC_RELEASE)
#define UPL_STORE_SEQ(p, v) __atomic_store_n((p), (v), __ATOMIC_SEQ_CST)
#define UPL_CAS(p, exp, des) __atomic_compare_exchange_n((p), (exp), (des), 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)
#else
#define UPL_LOAD(p) (*(p))
#define UPL_STORE(p, v) (*(p) = (v))
#define UPL_STORE_SEQ(p, v) (*(p) = (v))
#define UPL_CAS(p, exp, des) (*(p) == *(exp) ? (*(p) = (des), 1) : (*(exp) = *(p), 0))
#endif

static int upl_ctz32(uint32_t x) {
#if defined(__GNUC__) || defined(__clang__)
    return __builtin_ctz(x);
#else
    for (int i = 0; i < 32; i++) {
        if (x & (1u << i)) return i;
    }
    return 0;
#endif
}

static UplWasmSlab *upl_find_slab(const void *ptr, uintptr_t *out_base) {
    if (!ptr) return NULL;
    uintptr_t addr = (uintptr_t)ptr;
    for (UplWasmSlab *slab = UPL_LOAD(&g_upl_slab_head); slab; slab = UPL_LOAD(&slab->next)) {
        uintptr_t b = UPL_LOAD(&slab->base);
        if (b != 0 && addr >= b && (addr - b) < UPL_WASM_SLAB_SIZE) {
            *out_base = b;
            return slab;
        }
    }
    return NULL;
}

int __wrap_posix_memalign(void **memptr, size_t alignment, size_t size) {
    if (!memptr) return EINVAL;

    /*
     * On unmodified .NET 8/9/10 WASM (MS_BLOCK_ALLOC_NUM == 1), every SGen major heap block
     * calls posix_memalign(&res, 16384, 16384). Restricting slab allocation strictly to exact
     * single 16 KB pages guarantees free(ptr) / realloc(ptr) / malloc_usable_size(ptr) always
     * know the exact 16 KB allocation size without needing a length parameter.
     */
    if (alignment == UPL_WASM_PAGE_SIZE && size == UPL_WASM_PAGE_SIZE) {
        for (UplWasmSlab *slab = UPL_LOAD(&g_upl_slab_head); slab; slab = UPL_LOAD(&slab->next)) {
            uint64_t s = UPL_LOAD(&slab->state);
            while ((s & (UPL_SLAB_DETACHED | UPL_SLAB_BUSY)) == 0 && (uint32_t)s != 0xFFFFFFFFu) {
                int bit = upl_ctz32(~(uint32_t)s);
                uint64_t claim = 1ULL << bit;
                if (UPL_CAS(&slab->state, &s, s | claim)) {
                    *memptr = (void *)(UPL_LOAD(&slab->base) + (size_t)bit * UPL_WASM_PAGE_SIZE);
                    return 0;
                }
            }
        }

        void *raw = NULL;
        if (__real_posix_memalign(&raw, UPL_WASM_PAGE_SIZE, UPL_WASM_SLAB_SIZE) == 0) {
            for (UplWasmSlab *slab = UPL_LOAD(&g_upl_slab_head); slab; slab = UPL_LOAD(&slab->next)) {
                uint64_t exp = UPL_SLAB_DETACHED;
                if (UPL_LOAD(&slab->state) == UPL_SLAB_DETACHED &&
                    UPL_CAS(&slab->state, &exp, UPL_SLAB_DETACHED | UPL_SLAB_BUSY)) {
                    UPL_STORE(&slab->base, (uintptr_t)raw);
                    UPL_STORE(&slab->state, 1ULL);
                    *memptr = raw;
                    return 0;
                }
            }

            UplWasmSlab *node = (UplWasmSlab *)malloc(sizeof(UplWasmSlab));
            if (node) {
                node->base = (uintptr_t)raw;
                node->state = 1ULL;
                UplWasmSlab *head = UPL_LOAD(&g_upl_slab_head);
                do {
                    node->next = head;
                } while (!UPL_CAS(&g_upl_slab_head, &head, node));
                *memptr = raw;
                return 0;
            }
            __real_free(raw);
        }
        /* Near the 2 GB ceiling if a 512 KB slab fails, fall through to single-page posix_memalign */
    }

    return __real_posix_memalign(memptr, alignment, size);
}

void __wrap_free(void *ptr) {
    if (!ptr) return;

    if (((uintptr_t)ptr & (UPL_WASM_PAGE_SIZE - 1)) == 0) {
        uintptr_t b = 0;
        UplWasmSlab *slab = upl_find_slab(ptr, &b);
        if (slab) {
            uint32_t bit = (uint32_t)(((uintptr_t)ptr - b) / UPL_WASM_PAGE_SIZE);
            uint64_t rel = 1ULL << bit;
            uint64_t s = UPL_LOAD(&slab->state);
            for (;;) {
                if ((s & rel) == 0 || (s & (UPL_SLAB_DETACHED | UPL_SLAB_BUSY)) != 0)
                    abort();
                uint64_t next_s = s & ~rel;
                if ((uint32_t)next_s == 0)
                    next_s = UPL_SLAB_DETACHED | UPL_SLAB_BUSY;
                if (UPL_CAS(&slab->state, &s, next_s)) {
                    if (next_s == (UPL_SLAB_DETACHED | UPL_SLAB_BUSY)) {
                        UPL_STORE_SEQ(&slab->base, (uintptr_t)0);
                        __real_free((void *)b);
                        UPL_STORE(&slab->state, UPL_SLAB_DETACHED);
                    }
                    return;
                }
            }
        }
    }

    __real_free(ptr);
}

void *__wrap_realloc(void *ptr, size_t new_size) {
    if (!ptr) return malloc(new_size);

    if (((uintptr_t)ptr & (UPL_WASM_PAGE_SIZE - 1)) == 0) {
        uintptr_t b = 0;
        if (upl_find_slab(ptr, &b)) {
            if (new_size == 0) {
                __wrap_free(ptr);
                return NULL;
            }
            void *dst = malloc(new_size);
            if (!dst) return NULL;
            memcpy(dst, ptr, new_size < UPL_WASM_PAGE_SIZE ? new_size : UPL_WASM_PAGE_SIZE);
            __wrap_free(ptr);
            return dst;
        }
    }

    return __real_realloc(ptr, new_size);
}

size_t __wrap_malloc_usable_size(void *ptr) {
    if (ptr && ((uintptr_t)ptr & (UPL_WASM_PAGE_SIZE - 1)) == 0) {
        uintptr_t b = 0;
        if (upl_find_slab(ptr, &b))
            return UPL_WASM_PAGE_SIZE;
    }
    return __real_malloc_usable_size(ptr);
}

