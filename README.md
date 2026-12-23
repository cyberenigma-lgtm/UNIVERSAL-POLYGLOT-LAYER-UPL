> 🌐 **Idiomas / Languages:** [EN](docs/i18n/README.en.md) · [ES](docs/i18n/README.es.md) · [FR](docs/i18n/README.fr.md) · [NL](docs/i18n/README.nl.md) · [DE](docs/i18n/README.de.md) · [IT](docs/i18n/README.it.md) · [PT](docs/i18n/README.pt.md) · [RU](docs/i18n/README.ru.md) · [ZH](docs/i18n/README.zh.md) · [JA](docs/i18n/README.ja.md) · [KO](docs/i18n/README.ko.md) · [AR](docs/i18n/README.ar.md) · [HI](docs/i18n/README.hi.md) · [Índice](docs/i18n/INDEX.md)

# UPL+: Universal Polyglot Layer Plus — Systems Programming Language & Toolchain
## Lenguaje de Programación de Sistemas Determinista y Compilador Nativo C99

**Autor / Author:** José Manuel Moreno (*Noxferion*)  
**Versión / Version:** `3.0.0`  
**Licencia / License:** Apache License 2.0 (Open Core) — Autoría y especificación técnica registradas en **SafeCreative**

[![CI Native Tests](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL/actions/workflows/ci.yml)
[![Release: v3.0.0](https://img.shields.io/badge/Release-v3.0.0-blue.svg)](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL/releases/tag/v3.0.0)
[![License: Apache 2.0](https://img.shields.io/badge/License-Apache%202.0-blue.svg)](LICENSE)
[![SafeCreative Protected](https://img.shields.io/badge/SafeCreative-Obra%20Protegida-blue.svg)](https://www.safecreative.org)
[![Verification Suite](https://img.shields.io/badge/Tests-8%2F8%20Suites%20PASS-brightgreen.svg)](docs/SUITE_DE_PRUEBAS.md)
[![Package Manager](https://img.shields.io/badge/Package%20Manager-upl__pm%20(26%20SHA--256)-purple.svg)](tools/upl_pm.c)
[![C99 Transpiler](https://img.shields.io/badge/Transpiler-c2upl%20(C99%20to%20UPL%2B)-orange.svg)](tools/c2upl.c)
[![Pure C99](https://img.shields.io/badge/Toolchain-Pure%20C99-lightgrey.svg)](compiler/)

> **COMUNICADO TÉCNICO Y DE PROPIEDAD INTELECTUAL:**  
> ***UPL+*** *(Universal Polyglot Layer Plus)* es una tecnología de sistemas protegida legalmente en **SafeCreative**. La arquitectura del compilador (`compiler/`), la especificación de gramática formal EBNF, los motores de aritmética exacta COMP-3 BCD y los módulos de memoria están reservados conforme a las leyes internacionales de propiedad intelectual.

---

<p align="center">
  <img src="assets/logo_upl_oficial.png" alt="UPL Official Logo" width="220"/><br/>
  <img src="assets/upl_banner.jpg" alt="UPL+ Systems Programming Language Banner" width="850"/>
</p>

---

**UPL+ es una herramienta hecha mediante inteligencia artificial bajo dirección, arquitectura y auditoría humana.**

## Novedades clave en `v3.0.0`

1. **Lexer UTF-8 multilingüe (13 idiomas):** `EN`, `ES`, `FR/BE`, `NL/BE`, `DE`, `IT`, `PT`, `RU`, `ZH`, `JA`, `KO`, `AR` e `HI`. Todos convergen al mismo AST y compilan a ANSI C99 nativo.
2. **Ingesta políglota (20+ lenguajes fuente):** `convert_polyglot_source()` admite C/C++, Rust, Go, Python, JS/TS, Ruby (`.rb`), Perl, PHP, Lua, COBOL, Fortran, Pascal/Delphi, BASIC/VB, Ada, Lisp/Scheme, Prolog, ASM, SQL y formatos de configuración.
3. **Análisis semántico estricto (`compiler/upl_sema.c`):** tabla de símbolos por ámbitos, detección de redeclaraciones, incompatibilidades de tipo y asignación a variables inmutables (`let` vs `let mut`, incluyendo `AST_EXPR_ASSIGN`), con salida `archivo:linea:col: error:` y código de salida `1` (`--allow-sema-errors` opcional).
4. **Depuración en fuente con `#line` (`compiler/upl_codegen.c`):** emite directivas `#line <linea> "<archivo.upl>"` para depurar paso a paso con GDB/LLDB/VS Code.
5. **Interoperabilidad C/C++ bidireccional (`--emit-header`):** genera cabeceras `.h` limpias con *include guards* y `extern "C"`.
6. **Servidor LSP JSON-RPC 2.0 (`tools/upl_lsp.c` → `bin/upl_lsp.exe`):** soporta `initialize`, `didOpen`, `didChange`, `completion`, `hover`, `publishDiagnostics`, `shutdown` y `exit`, con límite de `4 MB` en `Content-Length` y lectura segura en bucle.
7. **Extensión VS Code / Antigravity (`extensions/upl-vscode/upl-lang-3.1.0.vsix`):** cliente LSP sin dependencias externas (`extension.js`) y comandos `uplc check`, `uplc run`, `--emit-header` y `uplc new`.
8. **Parser endurecido (`compiler/upl_parser.c`):** declaraciones adelantadas (`pub fn foo(...) -> i32;`), modificador `pub` opcional en campos de `struct` y guarda de progreso garantizado (`0` cuelgues en la auditoría de 200 archivos `.upl`).
9. **6 nuevos módulos estándar (`modules/std/`):** `str`, `vec`, `log`, `cli`, `regex`, `http` (**23 archivos `.upl` sin dependencias**, **26/26 módulos certificados SHA-256** en `upl.lock`).

---

## Inicio Rápido

```bash
# Crear un proyecto nuevo (src/main.upl, modules/, tests/, upl.json, .gitignore)
uplc new mi_proyecto

# Verificar léxico, sintaxis y reglas semánticas
uplc check src/main.upl

# Compilar y ejecutar en un solo paso
uplc run src/main.upl

# Emitir código C99 con directivas #line
uplc --emit-c src/main.upl

# Generar cabecera .h limpia con include guards y extern "C"
uplc --emit-header src/main.upl -o modulo.h

# Verificar integridad SHA-256 de módulos y entorno
upl_pm verify
uplc doctor
```

---

## ¿Qué puedes construir con UPL+?

| Dominio | Estado actual | Casos verificados |
| :--- | :--- | :--- |
| **Utilidades de Escritorio y CLI** | **Listo y probado** | `NeuroShell v0.6`, `NeuroFiles`, `NeuroTasks` (`52–66 KB`, `~10,8 MB` RAM) |
| **Servidores y Microservicios 24/7** | **Listo y probado** | `NeuroAMP` (`~9,0 MB` RAM) |
| **Motores Gráficos 2D / Bajo Nivel** | **Listo y probado** | `NEURO-GFX`, `DVTRGA`, `Neuro-OS-Desktop`, `NeuroMeter` |
| **Sistemas Operativos / *Bare-Metal*** | **Listo y probado** | `NeuroOS-Pure-UPL` (**41/41 archivos `.upl` verificados**) |
| **Software Financiero y Legado** | **Listo y probado** | Aritmética decimal exacta `comp3` (BCD) e ingesta COBOL/SQL/Pascal |
| **Juegos 3D Complejos / AAA** | **Vía `embed "c"`** | Requiere enlazar SDL, Raylib, OpenGL o Vulkan |
| **Genéricos / `extern "C"` / TLS nativo** | **En hoja de ruta (`v3.1+`)** | Monomorfización `vec<T>`, operador `?`, target `wasm32`, `std/tls` |

---

## Verificación en `v3.0.0`

* **Suite interna (`test.bat`):** **`8 / 8` suites pasadas (`0` fallos)** y **`26 / 26` módulos SHA-256**.
* **`NeuroOS-Pure-UPL` (SO):** **`41 / 41`** archivos verificados (`0` fallos).
* **Proyectos y repositorios:** `NeuroMeter` (`5/5`), `DVTRGA` (`1/1`), `MultiLang-ASM` (`1/1`), `MultiLang-ASM-Kids` (`1/1`), `NEURO-GFX` (`1/1`), `Neuro-OS-Desktop` (`1/1`), `Sovereign-Apps-Suite` (`7/7`), `Neuro-VideoGen-UPL` (`2/2`), `NeuroBlox_3D_UPL` (`1/1`), `NeuroShell/Files/Tasks` (`3/3`).
* **Auditoría de estrés (200 archivos `.upl`, timeout 3 s/archivo):** **`0` cuelgues (`HANG`)**.
* **Compilación:** `gcc -O2 -Wall -Wextra` con **`0` warnings** en `uplc.exe` y `upl_lsp.exe`.

---

## Documentación

* [`docs/MANUAL_UPL_COMPLETO.md`](docs/MANUAL_UPL_COMPLETO.md) — Manual completo en 6 bloques.
* [`docs/DOSIER_TECNICO_UPL_v3.0.0.md`](docs/DOSIER_TECNICO_UPL_v3.0.0.md) — Comparativa e inventario técnico `v2.x → v3.0.0`.
* [`docs/LANGUAGE_REFERENCE.md`](docs/LANGUAGE_REFERENCE.md) — Guía rápida de sintaxis canónica.
* [`docs/i18n/INDEX.md`](docs/i18n/INDEX.md) — Documentación en los 13 idiomas soportados.

---

## Autoría y Registro de Propiedad Intelectual

**Autor y Arquitecto:** José Manuel Moreno (*Noxferion*)  
Esta obra (`UPL+ v3.0.0`) conserva íntegramente su **registro de propiedad intelectual previo** en **SafeCreative**, manteniendo todos los derechos morales y de autoría originales del proyecto *Universal Polyglot Layer (UPL)* sobre su arquitectura, diseño y evolución.
