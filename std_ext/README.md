# UPL+ Stage 2 — Módulos `std_ext/` y Ejemplos GUI

> **BORRADOR DE ETAPA 2** — Paquete autocontenido, **sin código del SO ni imágenes privadas**.

## Transparencia de `embed { ... }` por módulo
| Módulo | Contenido | `% embed` |
|---|---|---:|
| `std_ext/math_pure.upl` | Matemática IEEE-754 `f64` (`0 <math.h>`, `0 libm`) | **`0.0 %`** |
| `std_ext/math_simd.upl` | `f32` rápido + PCG32 + Halton(2,3) | **`0.0 %`** |
| `std_ext/time_hr.upl` | Reloj de alta resolución (`QPC` / `CLOCK_MONOTONIC`) | `39.6 %` |
| `std_ext/fs_bin.upl` | Escritura `.ppm` (P6) y Radiance `.hdr` (RGBE) | `87.0 %` |
| `std_ext/win_gfx.upl` | Ventana Win32 GDI + API limpia `gfx_*` | `86.2 %` |

*(Los ejemplos 1–3 y `test_win_gfx.upl` tienen **`0` líneas de `embed`** en el código de aplicación. `ex4_app_launcher.upl` incluye explícitamente un helper `CreateProcessA`.)*

## Verificación
```powershell
powershell -ExecutionPolicy Bypass -File verify_stage2.ps1
```

