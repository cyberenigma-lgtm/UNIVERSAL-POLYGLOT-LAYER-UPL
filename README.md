> 🌐 **Languages:** **English** · [Español](docs/i18n/README.es.md) · [Français](docs/i18n/README.fr.md) · [Nederlands](docs/i18n/README.nl.md) · [Deutsch](docs/i18n/README.de.md) · [Italiano](docs/i18n/README.it.md) · [Português](docs/i18n/README.pt.md) · [Русский](docs/i18n/README.ru.md) · [中文](docs/i18n/README.zh.md) · [日本語](docs/i18n/README.ja.md) · [한국어](docs/i18n/README.ko.md) · [العربية](docs/i18n/README.ar.md) · [हिन्दी](docs/i18n/README.hi.md) · [Index](docs/i18n/INDEX.md)

# UPL+: Universal Polyglot Layer Plus

<p align="center">
  <img src="docs/release_v3.4.0/upl_v340_showcase.gif" alt="UPL+ v3.4.0 — Zero-Dependency C99, GLSL & 50-77 KB Binaries Showcase" width="100%"/>
</p>

**The lightweight polyglot coexistence layer — 13 human languages, deterministic ANSI C99, native FFI, and `83.7 KB` WebAssembly.**

> *UPL+ was not created to force everything into English or replace your languages — it is the optimization layer that lets them all coexist and compile to the same clean C99/WASM binary.*

**Author:** José Manuel Moreno (*Noxferion*) · **Version:** `3.4.0` (stable) · **`3.5.0-beta.1`** (new beta tag)

> **New in `v3.5.0-beta.1` (Beta):** One shared AST → **4 direct native targets** without GCC/LLVM/Emscripten (**Windows `PE32+` `1–3 KB`**, **Linux `ELF64` `161–604 B` `0F 05`**, **WebAssembly `40–259 B`**, **Bare-Metal `.bin` `31–158 B`**), **10-language canonical core** + structured **Pascal** frontend (`33/33` bit-for-bit identical `.text`), **2 OpenGL GPU games** (`~72–75 KB` each), **5-page Release Wiki**, and **`980/980` verified tests** (`0` warnings).  
> [Release Notes (`v3.5.0-beta.1`)](docs/beta/RELEASE_NOTES_v3.5.0-beta.1.md) · [Release Wiki](wiki/v3.5.0-beta.1/Home.md) · [Launch Article (EN)](docs/beta/LAUNCH_ARTICLE.en.md) · [Artículo (ES)](docs/beta/LAUNCH_ARTICLE.md) · [Games Showcase](games/README.md) · [`std_ext/`](std_ext/README.md) · [`i18n_10/`](i18n_10/README.md) · [`SHA256SUMS.txt`](SHA256SUMS.txt)

> **Stable `v3.4.0`:** [Release Notes (ES)](docs/RELEASE_NOTES_v3.4.0.md) · [Release Notes (EN)](docs/RELEASE_NOTES_v3.4.0.en.md) · [Games & GPU Showcase (ES)](docs/SHOWCASE_GAMES_v3.4.0.md) · [Games & GPU Showcase (EN)](docs/SHOWCASE_GAMES_v3.4.0.en.md) · [PDF Dossier (ES)](docs/UPL_v3.4.0_Technical_Dossier.pdf) · [PDF Dossier (EN)](docs/UPL_v3.4.0_Technical_Dossier.en.pdf)

[![CI Native Tests](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL/actions/workflows/ci.yml)
[![Interactive Playground](https://img.shields.io/badge/Playground-Live%20WASM%20(83.7%20KB)-0284c7.svg)](https://cyberenigma-lgtm.github.io/UNIVERSAL-POLYGLOT-LAYER-UPL/)
[![Release: v3.4.0](https://img.shields.io/badge/Release-v3.4.0-blue.svg)](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL/releases/tag/v3.4.0)
[![License: Apache 2.0](https://img.shields.io/badge/License-Apache%202.0-blue.svg)](LICENSE)
[![ASan/UBSan/LSan](https://img.shields.io/badge/Sanitizers-ASan%20%2B%20UBSan%20%2B%20LSan-brightgreen.svg)](.github/workflows/ci.yml)
[![Verification Suite](https://img.shields.io/badge/Tests-8%2F8%20Suites%20PASS-brightgreen.svg)](docs/SUITE_DE_PRUEBAS.md)
[![Package Manager](https://img.shields.io/badge/Package%20Manager-upl__pm%20(26%20SHA--256)-purple.svg)](tools/upl_pm.c)
[![C99 Transpiler](https://img.shields.io/badge/Transpiler-c2upl%20(C99%20to%20UPL%2B)-orange.svg)](tools/c2upl.c)
[![Pure C99](https://img.shields.io/badge/Toolchain-Pure%20C99-lightgrey.svg)](compiler/)

<p align="center">
  <img src="assets/logo_upl_oficial.png" alt="UPL Official Logo" width="210"/><br/>
  <img src="assets/upl_banner.jpg" alt="UPL+ Systems Programming Language Banner" width="820"/>
</p>

> **Open Core Licensing (see [LICENSE](LICENSE) & [NOTICE.md](NOTICE.md)):**  
> All code in this repository — the compiler (`compiler/`), `c2upl` transpiler, `upl_lsp` server, `upl_pm` package manager, `COMP-3 BCD` decimal runtime (`compiler/runtime/upl_comp3.c`), and standard library (`modules/std/`) — is **Open Source under the Apache License 2.0**.  
> Brand names/logos (`assets/`) and separate commercial engines excluded from this repository (`DVTRGAS-30`, `NeuroCOBOL`, `GXNOX`, `IAGROK`, `NUASM`, `NeuroWill`, `NEURO-OS Genesis`) remain protected trademarks and proprietary works registered under **SafeCreative** (see [NOTICE.md](NOTICE.md)).

---

## Understand UPL+ in 5 Seconds

Write systems code in **any of 13 human languages** (Spanish, English, Japanese, French, German, Arabic, Hindi, etc.) or ingest **20+ source languages** — every frontend converges to the **exact same AST and native ANSI C99 binary** with zero runtime overhead.

<table>
<tr>
<th width="50%">🇪🇸 Spanish (<code>hola.upl</code>)</th>
<th width="50%">🇯🇵 Japanese (<code>hello_ja.upl</code>)</th>
</tr>
<tr>
<td>

```upl
funcion sumar(a: i32, b: i32) -> i32 {
    sea resultado: i32 = a + b;
    retornar resultado;
}

funcion principal() -> i32 {
    sea total: i32 = sumar(20, 22);
    retornar total;
}
```

</td>
<td>

```upl
関数 sumar(a: i32, b: i32) -> i32 {
    変数 resultado: i32 = a + b;
    戻す resultado;
}

関数 main() -> i32 {
    変数 total: i32 = sumar(20, 22);
    戻す total;
}
```

</td>
</tr>
</table>

Both compile via `uplc` straight to native C99 (`gcc -O2`) with `#line` source-level debug directives and default binary hardening.

---

## Key Capabilities

* **Multilingual UTF-8 Lexer (13 languages):** `EN`, `ES`, `FR/BE`, `NL/BE`, `DE`, `IT`, `PT`, `RU`, `ZH`, `JA`, `KO`, `AR`, and `HI`.
* **Polyglot Source Ingestion (20+ languages):** C/C++, Rust, Go, Python, JS/TS, Ruby, Perl, PHP, Lua, COBOL, Fortran, Pascal/Delphi, BASIC/VB, Ada, Lisp/Scheme, Prolog, ASM, and SQL.
* **Strict Semantic Analyzer (`compiler/upl_sema.c`):** scoped symbol table, type mismatch detection, immutability checks (`let` vs `let mut`), and static **use-after-move** tracking (`move(x)` / `mover(x)`). Integrated directly into `uplc check`, `uplc run`, `uplc --emit-c`, and `upl_lsp`.
* **Native C FFI (`extern "C" fn`):** declare typed external C signatures cleanly without wrapping whole files in `embed "c"` blocks (see `tests/test_extern_c.upl`).
* **Default Binary Hardening (`compiler/main.c`):** automatically enables `-fstack-protector-strong -D_FORTIFY_SOURCE=2` plus `-fPIE -pie -Wl,-z,relro,-z,now` on Linux and `-Wl,--dynamicbase,--nxcompat,--high-entropy-va` on Windows (opt-out with `--freestanding` / `--no-hardening` for bare-metal kernels).
* **Source-Level Debugging (`#line`):** emits `#line <line> "<file.upl>"` directives for GDB/LLDB/VS Code debugging.
* **Bidirectional C/C++ Interop (`--emit-header`):** generates clean `.h` headers with include guards and `extern "C"`.
* **JSON-RPC 2.0 LSP Server (`tools/upl_lsp.c`):** `initialize`, `didOpen`, `didChange`, `completion`, `hover`, `publishDiagnostics`, `shutdown`, and `exit` with a `4 MB` `Content-Length` cap.
* **VS Code / Antigravity Extension (`extensions/upl-vscode/upl-lang-3.4.0.vsix`):** zero-dependency LSP client with universal `var` alias, `+17` programming-language aliases (`def`, `func`, `function`, `local`, `switch`, `package`, `require`, etc.), `uplc check`, `uplc run`, `--emit-header`, and `uplc new`.
* **Standard Library (`modules/std/`):** zero-dependency `.upl` modules including `ffi`, `result`, `arena` (`v3.4.0`, **64-byte hardware-aligned** via `_aligned_malloc` on Windows x64 and `posix_memalign` on Linux/macOS/Unix), `str`, `vec`, `dict`, `option`, `ring`, `slab`, `memory`, `io`, `fs`, `time`, `log`, `cli`, `threads`, `sync`, `channel`, `json`, `regex`, `http`, `net`, `crypto`, `math`, `tensor` (**26/26 SHA-256 certified** in `upl.lock`).
* **Stable C Runtime ABI (`compiler/runtime/upl_rt.{h,c}`):** `ABI v1` (`libupl_rt.a` `4,908 B` + `upl_rt.dll` `15,872 B`), host thread detection (`upl_rt_detect_threads`), `upl_rt_safe_thread_budget`, 3-way verified triad (`t2/t6/t8` with `FAIL_CLOSED` + opt-in `HONEYPOT`), and `UplPluginDescriptor` contract.
* **Real-World Coexistence & Streaming Examples:**
  * [`examples/coexistence_polyglot.upl`](examples/coexistence_polyglot.upl) — `ES + EN + FR + C99` sharing a single `std.arena` in one binary.
  * [`examples/terrain_stream_400mb.upl`](examples/terrain_stream_400mb.upl) — fixed-window streaming quantization (`1,450.5 MB/s`, `6.00 MB` peak staging RAM vs `762.94 MB` double copy).
  * [`examples/bsd_explorer.upl`](examples/bsd_explorer.upl) — native systems explorer example.

---

## `v3.4.0` Quantitative Leap & Zero-Dependency 3D/GPU Showcase

<p align="center">
  <img src="docs/release_v3.4.0/upl_v340_benchmarks.svg" alt="UPL+ v3.4.0 Benchmarks" width="100%"/>
</p>

| Metric | `v3.3.0` | `v3.4.0` | Gain |
| :--- | :--- | :--- | :--- |
| Alloc + reset (`1M` × 64 B) | `62.00 ms` (`calloc/free`) | **`9.00 ms` (`upl_rt_arena`)** | **`6.89×` faster** (`111.1 M ops/s`) |
| Multi-arena scaling (16 threads) | — | **`255.4 M ops/s` (zero-lock)** | **`align_err = 0`** |
| 400 MB streaming peak RAM | `762.94 MB` | **`6.00 MB` (`1,450.5 MB/s`)** | **`127×` less RAM** |
| Triad `t2/t6/t8` stress (`×2 → ×75`) | — | **`19.7M` cycles · `1.97M` flips blocked** | **`128 B` flat peak** |
| Strict C99 audit | — | **`-Wall -Wextra -Wpedantic -Wshadow -Werror`** | **`0` warnings · `23/23` PASS** |

*(Reproduce locally in 1 command: `powershell -File benchmarks/repro_v340.ps1`.)*

### Live Screenshots — Zero SDKs, Zero External Assets (`Intel(R) Graphics`)

<table>
<tr>
<td width="50%" align="center"><img src="docs/release_v3.4.0/screenshots/15_upl_3dsmax_studio_quad.jpg" alt="UPL+ 3ds Max Studio Pro"/><br/><b>UPL+ 3ds Max Studio Pro</b> — <code>64.0 KB</code> · <b>833.3 FPS</b> (4 viewports + UI + RGB gizmo)</td>
<td width="50%" align="center"><img src="docs/release_v3.4.0/screenshots/13_neon_drift_nos_316kmh.jpg" alt="Neon Drift v6 Speed"/><br/><b>Neon Drift v6 Speed</b> — <code>72.5 KB</code> · <b>275.8 FPS</b> (NFS-style NOS + GLSL HUD)</td>
</tr>
<tr>
<td width="50%" align="center"><img src="docs/release_v3.4.0/screenshots/11_aetheria_mmo_v6_ogre.jpg" alt="Aetheria MMO v6 Ogre"/><br/><b>Aetheria MMO v6</b> — <code>77.5 KB</code> · <b>52.1–78.8 FPS</b> (SDF ogre + lake reflections)</td>
<td width="50%" align="center"><img src="docs/release_v3.4.0/screenshots/08_doom_3d_gpu_glsl.jpg" alt="Doom 3D GPU GLSL"/><br/><b>Doom 3D GPU GLSL</b> — <code>54.5 KB</code> · <b>1,830.0 FPS</b> (pure GLSL raycaster)</td>
</tr>
</table>

👉 See all **15 clean screenshots & build commands**: [English](docs/SHOWCASE_GAMES_v3.4.0.en.md) · [Español](docs/SHOWCASE_GAMES_v3.4.0.md)

---

## Quickstart

```bash
# Create a new project (src/main.upl, modules/, tests/, upl.json, .gitignore)
uplc new my_project

# Lex, parse, and run full semantic checks (types, let mut, use-after-move)
uplc check src/main.upl

# Compile (with default hardening) and run in one step
uplc run src/main.upl

# Emit C99 with #line directives / generate a clean C/C++ header
uplc --emit-c src/main.upl
uplc --emit-header src/main.upl -o module.h

# Verify SHA-256 integrity of modules and environment
upl_pm verify
uplc doctor

# Run a reproducible silicon benchmark
uplc run benchmarks/mandelbrot/mandelbrot.upl
```

## Verified Live Benchmark & Security Gate (`v3.1-dev`)

Output from `pwsh examples/demo_completa_upl.ps1` (Windows x64 / Linux ELF):

```text
Absorcion = 4/4 (m.py, m.rs, m.cob, m.c -> AST & check OK)
Fuente .upl: 1,345 B -> C99 .c: 4,065 B -> Binario strip: 54,272 B (-81.7%)
Protecciones PE: HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT
Seguridad (use-after-move): PASS (bloqueado con exit=1)
uplc audit: 100.0% cobertura determinista, 0 fugas, PASSED
upl_pm verify: 26/26 modulos SHA-256 certificados
```

---

## Verification, Sanitizers & Fuzzing

* **CI (Windows x86_64 + Linux POSIX x86_64):** passes **8/8 verification suites (`0` failures)** and **26/26 SHA-256 module checks**.
* **AddressSanitizer + UndefinedBehaviorSanitizer + LeakSanitizer (Linux CI):** runs `test_lexer`, `test_parser`, `test_comp3`, and `uplc check` with `-fsanitize=address,undefined -fno-omit-frame-pointer` (**0 leaks, 0 overflows, 0 UB**).
* **Fuzzing Harnesses (`libFuzzer` / `AFL++`):**
  * [`tests/fuzz_lexer.c`](tests/fuzz_lexer.c) — UTF-8 lexer fuzzing target.
  * [`tests/fuzz_parser.c`](tests/fuzz_parser.c) — lexer + parser + sema pipeline fuzzing target.
* **Real-World Audits:** `NeuroOS-Pure-UPL` (`41/41`), `NeuroShell` / `NeuroFiles` / `NeuroTasks` (`3/3`, compiled with `extern "C" fn` and `defer`), `NeuroMeter` (`5/5`), `DVTRGA` (`1/1`), `NEURO-GFX` (`1/1`), `Neuro-OS-Desktop` (`1/1`), `Sovereign-Apps-Suite` (`7/7`).
* **Stress Audit (200 `.upl` files, 3 s timeout/file):** **`0` hangs (`HANG`)**.

---

## Capabilities Matrix (Honest Status)

| Domain | Status | Verified Examples |
| :--- | :--- | :--- |
| **Desktop Utilities & CLI** | **Ready & tested** | `NeuroShell v0.8` (`~10.8 MB` RAM), `NeuroFiles`, `NeuroTasks` |
| **24/7 Servers & Microservices** | **Ready & tested** | `NeuroAMP` (`~8.5 MB` RAM) |
| **2D Graphics & Low-Level Engines** | **Ready & tested** | `NEURO-GFX`, `DVTRGA`, `Neuro-OS-Desktop`, `NeuroMeter` |
| **Operating Systems / Bare-Metal** | **Ready & tested** | `NeuroOS-Pure-UPL` (`41/41` modules with `--freestanding`) |
| **Financial & Legacy Software** | **Ready & tested** | Exact `comp3` (BCD) decimal arithmetic & COBOL/SQL/Pascal ingestion |
| **Complex 3D / Raw GPU / Editors** | **Ready & tested** | OpenGL 3.3 Core & Vulkan 1.4 bare-metal (`0 SDK`): **3ds Max Studio Pro** (`833.3 FPS`), **Neon Drift v6** (`275.8 FPS`), **Aetheria MMO v6**, **Doom 3D GPU** (`1,830.0 FPS`) |
| **Generics / `?` / Native TLS** | **Roadmap (`v3.1+`)** | `vec<T>` monomorphization, `wasm32` target, `std/tls` |

---

## Documentation

* [`docs/MANUAL_UPL_COMPLETO.md`](docs/MANUAL_UPL_COMPLETO.md) — Complete 6-part language manual.
* [`docs/DOSIER_TECNICO_UPL_v3.0.0.md`](docs/DOSIER_TECNICO_UPL_v3.0.0.md) — Technical dossier (`v2.x → v3.0.0`).
* [`docs/LANGUAGE_REFERENCE.md`](docs/LANGUAGE_REFERENCE.md) — Canonical syntax quick reference.
* [`docs/i18n/INDEX.md`](docs/i18n/INDEX.md) — Documentation in all 13 supported languages (incl. [Spanish](docs/i18n/README.es.md)).
* [GitHub Wiki](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL/wiki) — Full wiki, CLI commands, and module structure.

---

## Authorship & Transparency

**Author & Architect:** José Manuel Moreno (*Noxferion*)  
UPL+ is developed using artificial intelligence under human direction, architecture, and audit. Open-source components are licensed under [Apache License 2.0](LICENSE); trademarks and excluded commercial engines remain covered by [NOTICE.md](NOTICE.md).
