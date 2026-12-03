## Description
Fixes #136152

On `browser-wasm`, `MS_BLOCK_ALLOC_NUM` is `1` and each 16 KB major GC heap block calls `mono_valloc_aligned(16384, 16384)` -> `posix_memalign(&res, 16384, 16384)`. Emscripten's `dlmalloc` satisfies each 16 KB–aligned request by allocating `size + alignment` (~32 KB) and freeing the unaligned leading slack. Because WebAssembly linear memory cannot shrink and is hard-capped at 2 GB (`EmccMaximumHeapSize`), consecutive 16 KB blocks alternate with ~16 KB gaps, doubling linear memory consumption (`2.00x`) and halving usable managed heap (~850 MB instead of ~1.7 GB).

Simply changing `MS_BLOCK_ALLOC_NUM` to `32` in `sgen-marksweep.c` alone is unsafe because `major_free_swept_blocks` releases sub-runs (`2..32` blocks) and single blocks via `mono_vfree` (`g_free`), which cannot free interior batch pointers.

### Changes in this PR
1. **`src/mono/mono/utils/mono-mmap-wasm.c` (Lock-Free 32-Page Slab Allocator)**:
   - Carves 16 KB-aligned whole-page requests (`1..32` pages, `<= 512 KB`) from 512 KB (`32 × 16 KB`) slabs allocated via `posix_memalign`, collapsing linear memory overhead from **2.00x down to 1.03x** with **zero changes to `sgen-marksweep.c` or `sgen-los.c`**.
   - Supports arbitrary single-page and partial sub-run frees in `mono_vfree(addr, length)` via per-slab 32-bit page bitmasks (`state` + `dirty_mask`), preserving `MONO_MMAP_NOZERO` semantics and lock-free STW safety (`sgen-memory-governor.c`).
   - Automatically detaches and returns whole 512 KB slabs to `g_free()` once all 32 pages in a slab are empty (`used_mask == 0`), allowing native allocations (e.g., Skia / interop) to reclaim swept GC memory, and recycles detached slab descriptors.
   - Passes non-slab allocations — including 512-byte card-aligned LOS objects (`<= LOS_SECTION_OBJECT_LIMIT`, PR #118099) and `> 1 MB` page-aligned LOS objects (`randomize_los_object_start` + `SGEN_ALIGN_DOWN_TO`) — directly through to `posix_memalign` / `g_free`.
   - Falls back cleanly to single-page `posix_memalign` if a 512 KB slab cannot be satisfied near the 2 GB ceiling.
2. **Regression Test (`WasmHeapBlockAllocationBenchmarkTest.cs`)**:
   - Verifies amortized `sbrk(0)` linear memory growth on `< 8000`-byte promoted major-block objects, staggered partial sweeps, zero-initialization on recycled pages, and `<= 1 MB` / `> 1 MB` LOS pass-through.
