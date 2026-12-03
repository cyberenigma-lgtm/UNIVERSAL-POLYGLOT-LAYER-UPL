# Issue #136152: [wasm][mono] GC Major Heap Blocks Doubling in Linear Memory

**Target Repository:** [`dotnet/runtime`](https://github.com/dotnet/runtime) (`a3788b7` / `main`)  
**Target Issue:** [#136152](https://github.com/dotnet/runtime/issues/136152)  
**Component:** `src/mono/mono/utils/mono-mmap-wasm.c` (Zero modifications to SGen)  
**Formal Verification Engine:** [UPL+ (Universal Polyglot Layer)](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL)  

---

## Overview

On `browser-wasm` (Mono), every 16 KB major GC heap block allocated via `mono_valloc_aligned(16384, 16384)` calls `posix_memalign(16384, 16384)` individually (`MS_BLOCK_ALLOC_NUM = 1`). Emscripten's `dlmalloc` satisfies each aligned request by allocating `size + alignment` (~32 KB) and freeing the leading unaligned slack, creating alternating ~16 KB gaps that double WebAssembly linear memory (`2.00x`) and prematurely hit the 2 GB `EmccMaximumHeapSize` ceiling at ~850 MB of managed heap.

Following code review against `dotnet/runtime` commit `a3788b7` ([#136152 comment](https://github.com/dotnet/runtime/issues/136152#issuecomment-7308848291)), this directory provides **both**:
1. **Upstream Fix (`patch_dotnet_136152.diff`)**: A lock-free, STW-safe 32-page (`512 KB`) slab allocator inside `mono-mmap-wasm.c` (`mono_valloc_aligned` / `mono_vfree`). **Requires zero changes to `sgen-marksweep.c` or `sgen-los.c`**, supports partial sub-run and single-page frees safely, returns empty 512 KB slabs back to `g_free()`, and passes 512-byte card-aligned (`<= 1 MB`) and page-aligned (`> 1 MB`) LOS objects straight through to `posix_memalign` / `g_free`.
2. **Zero-Source-Modification App-Level Capsule (`upl_wasm_slab_capsule.c`)**: Drop-in Emscripten linker wrapper (`-Wl,--wrap=posix_memalign -Wl,--wrap=free -Wl,--wrap=realloc -Wl,--wrap=malloc_usable_size`) usable today in `.NET 8 / 9 / 10` Blazor, Uno Platform, and Avalonia `.csproj` builds via `<NativeFileReference>` without recompiling `dotnet/runtime`.
3. **Alternative Minimal SGen Patch (`patch_dotnet_136152_sgen_minimal.diff`)**: `HOST_WIN32`-style early return in `major_free_swept_blocks` paired with `MS_BLOCK_ALLOC_NUM = 32` in `sgen-marksweep.c` (verified against `a3788b7`).

---

## Contents of This Directory

1. **[`patch_dotnet_136152.diff`](./patch_dotnet_136152.diff)** — Primary upstream patch against `src/mono/mono/utils/mono-mmap-wasm.c` (`git apply --check` verified against `a3788b7` / `main`; `0` lines changed in `sgen`).
2. **[`upl_wasm_slab_capsule.c`](./upl_wasm_slab_capsule.c)** — Drop-in `.csproj` linker capsule for `.NET 8 / 9 / 10` WASM apps (zero changes to `dotnet/runtime`).
3. **[`patch_dotnet_136152_sgen_minimal.diff`](./patch_dotnet_136152_sgen_minimal.diff)** — Alternative minimal 2-hunk `sgen-marksweep.c` patch (`HOST_WIN32` pattern).
4. **[`wasm_heap_audit.upl`](./wasm_heap_audit.upl)** — Native UPL+ verification & torture suite testing linear memory amortization (`2.00x -> 1.03x`), interior partial sub-run frees, `MONO_MMAP_NOZERO` dirty-page zeroing, `<= 1 MB` / `> 1 MB` LOS pass-through, and full slab reclamation.
5. **[`WasmHeapBlockAllocationBenchmarkTest.cs`](./WasmHeapBlockAllocationBenchmarkTest.cs)** — xUnit regression test measuring `sbrk(0)` growth on promoted `< 8000`-byte major-block objects, staggered sweeps, and LOS frees.
6. **[`PR_DESCRIPTION.md`](./PR_DESCRIPTION.md)** & **[`DOCUMENTATION_TECHNICAL_EN.md`](./DOCUMENTATION_TECHNICAL_EN.md)** — PR summary and architectural safety analysis.

---

## Quick Verification

### 1. Apply Upstream Patch (`dotnet/runtime` `main` / `a3788b7`):
```bash
git apply --check patch_dotnet_136152.diff
git apply patch_dotnet_136152.diff
```

### 2. App-Level Workaround in Existing `.NET 8 / 9 / 10` WASM `.csproj` (Zero Runtime Rebuild):
```xml
<ItemGroup>
  <NativeFileReference Include="upl_wasm_slab_capsule.c" />
</ItemGroup>
<PropertyGroup>
  <EmccExtraLDFlags>$(EmccExtraLDFlags) -Wl,--wrap=posix_memalign -Wl,--wrap=free -Wl,--wrap=realloc -Wl,--wrap=malloc_usable_size</EmccExtraLDFlags>
</PropertyGroup>
```

### 3. Run the UPL+ Torture Benchmark:
```bash
uplc --emit-c wasm_heap_audit.upl
gcc -std=c99 -O2 -I ../../compiler/runtime wasm_heap_audit.upl.c -o wasm_heap_audit
./wasm_heap_audit
```
