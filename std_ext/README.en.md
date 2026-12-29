# UPL+ Stage 2 — `std_ext/` Modules & GUI Examples

> **STAGE 2 DRAFT** — Self-contained package, **zero OS code, zero private images**.

## Honest `embed { ... }` disclosure per module
| Module | Purpose | `% embed` |
|---|---|---:|
| `std_ext/math_pure.upl` | Pure IEEE-754 `f64` math (`0 <math.h>`, `0 libm`) | **`0.0 %`** |
| `std_ext/math_simd.upl` | Fast `f32` + PCG32 + Halton(2,3) | **`0.0 %`** |
| `std_ext/time_hr.upl` | High-resolution clock (`QPC` / `CLOCK_MONOTONIC`) | `39.6 %` |
| `std_ext/fs_bin.upl` | `.ppm` (P6) & Radiance `.hdr` (RGBE) writer | `87.0 %` |
| `std_ext/win_gfx.upl` | Win32 GDI window + clean `gfx_*` API | `86.2 %` |

*(Examples 1–3 and `test_win_gfx.upl` contain **`0` lines of `embed`** in user application code. `ex4_app_launcher.upl` explicitly includes a small `CreateProcessA` helper.)*

## Verification
```powershell
powershell -ExecutionPolicy Bypass -File verify_stage2.ps1
```

