## [3.4.0] - 2026-12-27 — Polyglot Coexistence, 64B Hardware Arena & Strict C99 Edition
### Added & Fixed
- **Linear Hardware-Aligned Arena (`modules/std/arena.upl`):** 64-byte aligned backing allocation (`_aligned_malloc` on Windows x64, `posix_memalign` on Linux/macOS/Unix, ANSI C `malloc` fallback), `arena_marcar`/`arena_restaurar`, `arena_pico`, `O(1)` reset, and overflow/OOM guards.
- **Strict Arena Stress Test (`tests/test_std_arena_stress.upl`):** 10,000 reset/alloc cycles, `p64 % 64 == 0` assertion, `UINT64_MAX` overflow checks, non-power-of-two alignments, zero-init after reset, and NULL safety.
- **Cross-Platform Exit Code Propagation (`compiler/main.c`):** `uplc run` now returns the real child process exit code (`return run_ret;` on Windows, `WIFEXITED/WEXITSTATUS` on POSIX).
- **Programming-Language Aliases (`compiler/lexer.c`):** added `def`, `func`, `function`, `proc`, `sub`, `defun`, `local`, `dim`, `constexpr`, `final`, `record`, `switch`, `package`, `namespace`, `include`, `require`, and `export` (zero runtime overhead).
- **Dotted Imports Across All 14 Aliases (`compiler/main.c`):** `require std.arena;`, `include std.result;`, and all human-language import keywords now resolve `modules/std/*.upl`.
- **Coexistence Examples & Tests:** `examples/coexistence_polyglot.upl` (`ES + EN + FR + C99` sharing one `std.arena`) and `tests/test_polyglot_prog_langs.upl`.
- **Cleaner C99 Codegen (`compiler/upl_codegen.c`):** eliminated duplicate unreachable `defer` blocks after `return` and silenced unused `argc`/`argv` in `main()` for clean `-std=c99 -O2 -Wall -Wextra -Wpedantic -Wshadow -Werror` compilation.
- **WASM Playground & Extension:** added `🌐 Coexistencia (Py/Go/JS/ES)` preset, inline SVG favicon (0 404s), `Status : BLOCKED (error)` audit feedback, fixed `defer LIFO` preset signature, and updated `syntaxes/upl.tmLanguage.json`.
- **Strict Verification Suite (`tests/run_strict_suite.ps1`):** `PASS=9 | FAIL=0` under `-Werror`.
- **Release Notes:** [docs/RELEASE_NOTES_v3.4.0.md](docs/RELEASE_NOTES_v3.4.0.md).

---
## [3.3.0] - 2026-12-27 — Antigravity IDE Extension & Diagnostics Edition
### Added & Changed
- **Extensión oficial UPL+ v3.3.0 para Antigravity IDE / VS Code (`extensions/upl-vscode/`):**
  - Empaquetada como `extensions/upl-vscode/upl-lang-3.3.0.vsix` (`40,125 bytes`) e instalada en local en `.antigravity-ide/extensions` y `.antigravity/extensions`.
  - Resaltado de sintaxis actualizado (`syntaxes/upl.tmLanguage.json`) con el alias `var`.
  - Nuevos snippets (`snippets/upl.json`): `var`, `varm` (`var mut`) y `ffi` (`importar std.ffi;`).
  - `bin/upl_lsp.exe` recompilado contra el `compiler/lexer.c` actualizado.
- **Notas de release:** [docs/RELEASE_NOTES_v3.3.0.md](docs/RELEASE_NOTES_v3.3.0.md).

---
## [3.2.0] - 2026-12-25 — Universal `var`, Dotted `std.*` Imports & Native `std::ffi` (`c4a8cfb`)
### Added & Fixed
- **Alias universal `var` (`compiler/lexer.c`):** mapeado a `TOKEN_KEYWORD_LET` (inmutable por defecto; `var mut` para mutar).
- **Imports con punto (`compiler/main.c`):** `importar std.<modulo>;` resuelve `modules/std/<modulo>.upl`.
- **Puente FFI nativo (`modules/std/ffi.upl`):** `ffi_open`, `ffi_sym`, `ffi_close`, `ffi_call_*` multiplataforma (Windows `kernel32.dll` / POSIX `dlopen`).
- **Verificación:** `19/19 PASS` en auditoría de 5 fases (`tests/test_v320_var_alias.upl`, `tests/test_std_ffi.upl`).

---
## [3.1.0] - 2026-12-25 — WASM LSP JSON Diagnostics (`911a7e8`)
### Added & Fixed
- **`wasm_check_and_emit_json` (`tools/upl_wasm.c`):** diagnósticos JSON compatibles con LSP en `upl_core.wasm` (**`85,674 bytes` / `83.7 KB`**) compilado con Emscripten `emcc -O2` y `upl_parser_free()` en todas las salidas.

---
## [3.0.0] - 2026-12-22 — Universal Polyglot Mega Update (Local Pre-Release)
### Added
- **UTF-8 Multilingual Lexer (`compiler/lexer.c`):** Native keyword support across **13 human languages**: English, Spanish, French/Belgian, Dutch/Belgian, German, Italian, Portuguese, Russian (`Русский`), Chinese (`中文`), Japanese (`日本語`), Korean (`한국어`), Arabic (`العربية`), and Hindi (`हिन्दी`).
- **Expanded Polyglot Source Absorption (`compiler/main.c`):** Supports `.c`, `.h`, `.cpp`, `.cc`, `.cxx`, `.hpp`, `.py`, `.js`, `.mjs`, `.ts`, `.rs`, `.go`, `.java`, `.cs`, `.sql`, `.sh`, `.bat`, `.ps1`, `.json`, `.yaml`, `.yml`, `.toml`.
- **New `uplc` CLI Commands:** `-h/--help/help/ayuda`, `check/verificar`, `fmt/formatear [-w]`, `repl`, `stats` (fixed raw-block skipping), `list/modulos`, `languages/lenguajes/langs`, and `doctor/info/estado`.
- **6 New Zero-Dependency Standard Library Modules (`modules/std/`):** `str.upl`, `vec.upl`, `log.upl`, `cli.upl`, `regex.upl`, and `http.upl`.
- **New Verification Suites:** `tests/test_v300_multilang.upl` and `tests/test_v300_wave2.upl`.

---
## - 2026-12-03 — Open Core Edition (Apache 2.0)
### Changed & Consolidated
- **Open Core Separation:** Extracted proprietary commercial engines (`DVTRGAS-30`, `NeuroCOBOL`, `GXNOX`, `IAGROK`, `NUASM`) to a separate private repository (`UPL-Enterprise-Engines`) and consolidated repository history into a clean baseline. See [docs/OPEN_CORE_MIGRATION.md](docs/OPEN_CORE_MIGRATION.md) for full details.
- **License Standardization:** Relicense the open-source compiler (`uplc`), transpiler (`c2upl`), static audit engine (`uplc audit`), and standard library (`modules/std/`) under **Apache License 2.0**.
- **Verification:** Certified 8/8 automated test suites and SHA-256 manifest integrity (`upl_pm verify`) across all 20 Open Core modules.

---
# Registro de Cambios (Changelog) - Universal Polyglot Layer (UPL+)

Todas las modificaciones notables de UPL+ se documentan en este archivo conforme al estándar [Keep a Changelog](https://keepachangelog.com/es-ES/1.1.0/).

---

## [2.3.0] - 2026-11-28 — Sovereign Systems & Tier-1 Upstream Verification Edition

### Resumen de la Versión
Esta versión mayor consolida a UPL+ como lenguaje y toolchain de ingeniería de sistemas soberana, incorporando el Quickstart multiplataforma de 30 segundos (`examples/quickstart_30s.upl`), el motor nativo de auditoría (`uplc audit`), y las lecciones y patrones arquitectónicos derivados de auditorías técnicas sobre bases de código de producción de Nivel 1 (Microsoft .NET Runtime, Windows PowerToys `#51448`, `#50647`, `#51546`, `#51077`, `#52414`, Mono WASM Runtime, Win32 Kernel, HTTP/2 Sockets).

### Novedades y Características Principales

#### 1. Motor de Auditoría Estática Formal Integrado (`uplc audit`)
- **Subcomando nativo:** `uplc audit <archivo.upl> [-o reporte.md]` evalúa formalmente en tiempo de compilación y análisis estático:
  - Ciclo de vida y afinidad de recursos (aperturas vs limpiezas `defer` LIFO).
  - Jerarquía estática de mutexes para prevención matemática de deadlocks ABBA.
  - Inmutabilidad profunda en estructuras compartidas (`shared readonly`).
- Emisión de informes estructurados en Markdown aptos para auditorías de seguridad, certificaciones aeronáuticas y pull requests técnicos.

#### 2. Cinco Nuevas Palabras Clave de Sistemas y Concurrencia
- **`own` / `propio`:** Calificador de propiedad lineal para handles y memoria nativa. Evita fugas por retorno anticipado.
- **`move` / `mover`:** Semántica de transferencia explícita de propiedad sin duplicación de descriptores.
- **`lock_rank(N)` / `rango_bloqueo(N)`:** Declaración de jerarquía y prioridad en mutexes; previene inversiones de bloqueo en compilación.
- **`shared` / `compartido`:** Marcador explícito de entidades accesibles entre múltiples hilos.
- **`readonly` / `solo_lectura`:** Garantía de inmutabilidad profunda y const transitivo en tiempo de compilación.

#### 3. Nuevos Módulos en Biblioteca Estándar (`modules/std/`)
- **`std/ring` (`ring.upl`):** Búfer circular estático y acotado con desalojo determinista $O(1)$ de entradas antiguas; elimina desbordamientos de memoria en telemetría y logging.
- **`std/slab` (`slab.upl`):** Asignador en superbloques alineados a página (4 KB) con free-list intrínseca $O(1)$; erradica la fragmentación de heap y la duplicación de páginas de memoria virtual.
- **`std/sync` (`sync.upl`):** Primitivas de sincronización jerárquica con verificación de rango ascendente, impidiendo ciclos de adquisición cruzada.
- **`std/channel` (`channel.upl`):** Sincronización multi-productor (MPSC) garantizando entrega atómica y libre de corrupción bajo alta concurrencia.
- **`net/gh_bot_radar` (`modules/net/gh_bot_radar.upl`):** Motor nativo C99/WinHTTP de detección anti-bots y granjas de *follow-farming* en GitHub con calibración **0% falsos positivos** (protección de cuentas recientes, repositorios privados y autores OSS prolíficos) + **Mini Base de Vigilancia Conductual de 5 Días** (`gh_bot_watchlist.db`) que mide la evolución temporal ($\Delta\text{following}/\text{día}$ vs commits reales) antes de emitir veredicto definitivo (`CONFIRMED_BOT` / `CLEARED_HUMAN`).

#### 4. Cumplimiento 100% de Estándares Comunitarios de GitHub
- Inclusión formal de:
  - `CODE_OF_CONDUCT.md` (Adaptación estricta de Contributor Covenant v2.1 para ingeniería de sistemas).
  - `CONTRIBUTING.md` (Norma de cero binarios commitados, compilación limpia con UPLC, pruebas 100% verdes en `test.bat`).
  - `.github/ISSUE_TEMPLATE/` (`bug_report.md`, `feature_request.md`, `system_audit_case.md`).
  - `.github/pull_request_template.md`.
  - `ACCESSIBILITY.md` (Declaración de accesibilidad WCAG 2.1 Nivel AA para terminales y documentación técnica).

#### 5. Extensiones de Entorno y Herramientas
- **Visual Studio Code / Cursor / VSCodium:** Actualización de extensión oficial a **v2.3.0** (`upl-lang-2.3.0.vsix`) con resaltado de sintaxis bilingüe para las nuevas palabras clave y tipos de sistemas.
- **Gestor de Paquetes (`upl_pm`):** Registro de nuevos módulos estándar y validación estricta SHA-256 en `upl.lock` para los 33 módulos oficiales.
- **Suite Maestra de Verificación (`test.bat`):** 8/8 fases automatizadas en verde con 0 fallos.

---

## [2.2.3] - 2026-10-29
- Módulo `std/tensor` para tensores lineales de inteligencia artificial.
- Módulo `std/crypto` con implementación en silicio de SHA-256 y CRC-32C Castagnoli por hardware.
- Canales atómicos lock-free con semántica MPSC inicial.
- Eliminación de advertencias de compilación y optimización de transpilador `c2upl`.

