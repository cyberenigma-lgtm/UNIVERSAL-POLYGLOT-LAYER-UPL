# UPL+ v3.4.0 — Polyglot Coexistence, 64B Hardware Arena, Runtime ABI & Strict C99

> **Status:** Built and verified **locally** (`2026-12-27`). **NOT published yet** to GitHub.
> **Languages:** [Español](RELEASE_NOTES_v3.4.0.md) · **English**
> **PDF Dossier:** [ES](UPL_v3.4.0_Technical_Dossier.pdf) · [EN](UPL_v3.4.0_Technical_Dossier.en.pdf)

<p align="center">
  <img src="release_v3.4.0/upl_v340_architecture.svg" alt="UPL+ v3.4.0 Architecture" width="100%"/>
</p>

## What Changed Since **`v3.3.0`**

| Area | `v3.3.0` (published) | `v3.4.0` (verified locally) | Gain |
|---|---|---|---|
| Alloc + reset (`1M` × 64 B) | `62.00 ms` (`calloc/free`) | **`9.00 ms` (`upl_rt_arena`)** | **`6.89×` faster** (`111.1 M ops/s`) |
| Multi-arena scaling (1→16 threads) | Not available | **`255.4 M ops/s` (zero-lock)** | **`align_err = 0`** |
| Host-safe thread detection | Not available | **`upl_rt_detect_threads` (`22` on GT1)** | **`safe_thread_budget`** reserves headroom |
| 400 MB streaming (`100M` float32) | `762.94 MB` peak (double copy) | **`6.00 MB` peak (`1,450.5 MB/s`)** | **`127×` less RAM** |
| Runtime / Plugin C ABI | Not available | **`libupl_rt.a` (`4,908 B`) + `upl_rt.dll` (`15,872 B`)** | **C99 + Python `ctypes`** |
| `t2/t6/t8` triad + guard policy | Not available | **`FAIL_CLOSED` + opt-in `HONEYPOT`** | **`1.97M` flips blocked** |
| Programming-language aliases | `let`/`var`/`fn` | **`+17` aliases** (`def/func/function/local/switch/...`) | **Zero-overhead coexistence** |
| Dotted imports (`std.*`) | `2` (`import`, `importar`) | **`14` aliases** (incl. `require`, `include`) | **`7×` coverage** |
| `uplc.exe run` exit code | Always returned `0` | **Real exit code (Win + POSIX)** | **`FAIL42_EXIT=42`** |
| Strict C99 compilation | No master suite | **`-std=c99 -O2 -Wall -Wextra -Wpedantic -Wshadow -Werror`** | **`0` warnings** |
| WASM Playground (`83.7 KB`) | `favicon` 404 / `#audit PASS` on error | **0 errors, `BLOCKED (error)`, Coexistence preset** | **Ready locally** |

<p align="center">
  <img src="release_v3.4.0/upl_v340_benchmarks.svg" alt="UPL+ v3.4.0 Benchmarks" width="100%"/>
</p>

## New Adoption & Reproducibility Docs
- **Stability & ABI Policy:** [`docs/STABILITY_ABI.md`](STABILITY_ABI.md) (`UPL_RT_ABI_VERSION = 1`, SemVer).
- **One-Command Reproducible Benchmark:** `powershell -File benchmarks/repro_v340.ps1`.
- **5-Minute Python Drop-In (`ctypes`):** `python examples/dropin_python/demo_dropin.py` *(includes the honest caveat that per-64B FFI crossings lose to Python `bytearray()` — batch processing in C99 is where the real `6.89×` / `1,450.5 MB/s` win lives)*.
- **Games, 3D Studio & Raw GPU Showcase (Zero Dependencies):** [`docs/SHOWCASE_GAMES_v3.4.0.en.md`](SHOWCASE_GAMES_v3.4.0.en.md) (`15` clean cropped screenshots: **UPL+ 3ds Max Studio Pro `833.3 FPS` / `64.0 KB`**, **UPL+ 3D Studio Mirror `390.0 FPS`**, **Neon Drift v6 Speed `275.8 FPS` / `72.5 KB`**, **Aetheria MMO v6 Ogre `77.5 KB`**, **Doom 3D GPU GLSL `1,830.0 FPS`**, **OpenGL 3.3 PBR `296–494 FPS`**, **Vulkan 1.4 Baremetal `51.5 KB`**, **R-Type**, **Pang!**, and **Wolfenstein 3D Ultra**).

<p align="center">
  <img src="release_v3.4.0/screenshots/11_aetheria_mmo_v6_ogre.jpg" alt="Aetheria MMO v6 Ogre in UPL+" width="100%"/>
</p>
- **Deep Stress Verification:** `tests/stress_deep_v340.c` (`5M` arena cycles + `2,000` lifecycles + `101,024` flips) and `tests/stress_ramp_x75.c` (`×2 → ×75`, `19.7M` cumulative cycles, flat `128 B` peak).

## Full Local Verification Summary
- **Strict master suite:** `tests/run_strict_suite.ps1` → **`PASS=9 | FAIL=0`** (`-Werror`).
- **Backwards compatibility `v2.3 → v3.3`:** **`14/14 PASS`** (`0` regressions).
- **Runtime `libupl_rt.a` + `upl_rt.dll`:** **`C99_GUARD_EXIT=0`**, **`PY_GUARD_EXIT=0`**, **`DEEP_EXIT=0`**, **`RAMP_EXIT=0`**.
- **Pre-publish checklist:** (1) replace `bin/upl_lsp.exe` with `bin/upl_lsp_new.exe` once the IDE is closed and repack `upl-lang-3.4.0.vsix`; (2) pushing to `main` triggers `deploy-playground.yml` to rebuild `upl_core.wasm` for GitHub Pages.

