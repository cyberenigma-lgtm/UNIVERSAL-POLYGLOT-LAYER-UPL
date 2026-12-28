# UPL+ v3.4.0 — Convivencia Políglota, Arena 64 B, Runtime ABI y Verificación Estricta

> **Estado:** Preparada y verificada **en local** (`2026-12-27`). **NO publicada todavía** en GitHub.
> **Idiomas:** **Español** · [English](RELEASE_NOTES_v3.4.0.en.md)
> **Dossier PDF:** [ES](UPL_v3.4.0_Technical_Dossier.pdf) · [EN](UPL_v3.4.0_Technical_Dossier.en.pdf)

<p align="center">
  <img src="release_v3.4.0/upl_v340_architecture.svg" alt="Arquitectura UPL+ v3.4.0" width="100%"/>
</p>

## Qué cambia respecto a **`v3.3.0`**

| Área | `v3.3.0` (publicada) | `v3.4.0` (local verificada) | Mejora |
|---|---|---|---|
| Asignación + reset (`1M` × 64 B) | `62.00 ms` (`calloc/free`) | **`9.00 ms` (`upl_rt_arena`)** | **`6.89×` más rápido** (`111.1 M ops/s`) |
| Escalado multi-arena (1→16 hilos) | No existía | **`255.4 M ops/s` (*zero-lock*)** | **`align_err = 0`** |
| Detección segura de hilos host | No existía | **`upl_rt_detect_threads` (`22` en GT1)** | **`safe_thread_budget`** reserva margen |
| Streaming 400 MB (`100M` float32) | `762.94 MB` pico (copia doble) | **`6.00 MB` pico (`1,450.5 MB/s`)** | **`127×` menos RAM** |
| Runtime / Plugin ABI | No existía | **`libupl_rt.a` (`4,908 B`) + `upl_rt.dll` (`15,872 B`)** | **C99 + Python `ctypes`** |
| Tríada `t2/t6/t8` + política | No existía | **`FAIL_CLOSED` + `HONEYPOT` opt-in** | **`1.97M` flips bloqueados** |
| Alias de lenguajes de programación | `let`/`var`/`fn` | **`+17` alias** (`def/func/function/local/switch/...`) | **Convivencia sin overhead** |
| Imports con punto (`std.*`) | `2` (`import`, `importar`) | **`14` alias** (incl. `require`, `include`) | **`7×` cobertura** |
| Exit code en `uplc.exe run` | Devolvía `0` siempre | **Exit code real (Win + POSIX)** | **`FAIL42_EXIT=42`** |
| Compilación C99 estricta | Sin suite maestra | **`-std=c99 -O2 -Wall -Wextra -Wpedantic -Wshadow -Werror`** | **`0` warnings** |
| Playground WASM (`83.7 KB`) | `favicon` 404 / `#audit PASS` en error | **0 errores, `BLOCKED (error)`, preset Coexistencia** | **Listo en local** |

<p align="center">
  <img src="release_v3.4.0/upl_v340_benchmarks.svg" alt="Benchmarks UPL+ v3.4.0" width="100%"/>
</p>

## Nuevos documentos y utilidades incluidos
- **Estabilidad y ABI:** [`docs/STABILITY_ABI.md`](STABILITY_ABI.md) (`UPL_RT_ABI_VERSION = 1`, SemVer).
- **Benchmark reproducible en 1 comando:** `powershell -File benchmarks/repro_v340.ps1`.
- **Demo *drop-in* Python (`ctypes`):** `python examples/dropin_python/demo_dropin.py` *(incluye la medición honesta sobre el peaje de cruzar `ctypes` por bloque pequeño frente a procesar lotes en C99)*.
- **Galería de juegos, editor 3D y demos GPU (cero dependencias):** [`docs/SHOWCASE_GAMES_v3.4.0.md`](SHOWCASE_GAMES_v3.4.0.md) (`15` capturas limpias sin escritorio: **UPL+ 3ds Max Studio Pro `833.3 FPS` / `64.0 KB`**, **UPL+ 3D Studio Mirror `390.0 FPS`**, **Neon Drift v6 Speed `275.8 FPS` / `72.5 KB`**, **Aetheria MMO v6 Ogro `77.5 KB`**, **Doom 3D GPU GLSL `1,830.0 FPS`**, **OpenGL 3.3 PBR `296–494 FPS`**, **Vulkan 1.4 Baremetal `51.5 KB`**, **R-Type**, **Pang!** y **Wolfenstein 3D Ultra**).

<p align="center">
  <img src="release_v3.4.0/screenshots/11_aetheria_mmo_v6_ogre.jpg" alt="Aetheria MMO v6 Ogro en UPL+" width="100%"/>
</p>
- **Estrés extremo verificado:** `tests/stress_deep_v340.c` (`5M` ciclos arena + `2,000` lifecycles + `101,024` flips) y `tests/stress_ramp_x75.c` (`×2 → ×75`, `19.7M` ciclos totales, `128 B` constantes).

## Verificación total (local)
- **Suite estricta:** `tests/run_strict_suite.ps1` → **`PASS=9 | FAIL=0`** (`-Werror`).
- **Retrocompatibilidad `v2.3 → v3.3`:** **`14/14 PASS`** (`0` regresiones).
- **Runtime `libupl_rt.a` + `upl_rt.dll`:** **`C99_GUARD_EXIT=0`**, **`PY_GUARD_EXIT=0`**, **`DEEP_EXIT=0`**, **`RAMP_EXIT=0`**.
- **Pendientes antes de publicar:** (1) sustituir `bin/upl_lsp.exe` por `bin/upl_lsp_new.exe` al cerrar el IDE y reempaquetar `upl-lang-3.4.0.vsix`; (2) al hacer `push` a `main`, `deploy-playground.yml` recompilará `upl_core.wasm` en GitHub Pages.
