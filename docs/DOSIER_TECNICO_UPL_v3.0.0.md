> 🌐 **Idiomas / Languages:** [EN](i18n/README.en.md) · [ES](i18n/README.es.md) · [FR](i18n/README.fr.md) · [NL](i18n/README.nl.md) · [DE](i18n/README.de.md) · [IT](i18n/README.it.md) · [PT](i18n/README.pt.md) · [RU](i18n/README.ru.md) · [ZH](i18n/README.zh.md) · [JA](i18n/README.ja.md) · [KO](i18n/README.ko.md) · [AR](i18n/README.ar.md) · [HI](i18n/README.hi.md) · [Índice](i18n/INDEX.md)

# Dosier Técnico — UPL+ (Universal Polyglot Layer) `v3.0.0`

**Estado:** rama local verificada (pendiente de publicación en GitHub).  
**Suite de verificación:** `cmd /c test.bat` → **8/8 suites pasadas (0 fallos)**.  
**Integridad de módulos:** `upl.lock` → **26/26 módulos certificados SHA-256**.

---

## 1. Resumen de evolución (`v2.x` → `v3.0.0`)

| Área | Base previa (`v2.x`) | Estado actual (`v3.0.0`, local) |
|---|---|---|
| **Lexer** | Bilingüe `EN`/`ES` | UTF-8 multilingüe (**13 idiomas**: `EN`, `ES`, `FR/BE`, `NL/BE`, `DE`, `IT`, `PT`, `RU`, `ZH`, `JA`, `KO`, `AR`, `HI`) |
| **Ingesta políglota (`convert_polyglot_source`)** | Subconjunto básico | **20+ lenguajes fuente** (incluye Ruby `.rb`, Perl, PHP, Lua, COBOL, Fortran, Pascal/Delphi, BASIC/VB, Ada, Lisp/Scheme, Prolog, ASM, SQL, JSON/YAML/TOML, JS/TS, Python, Rust, Go, Java, C#, C/C++) |
| **Pipeline de compilación** | Lexer → Parser → Codegen C99 | Lexer → Parser → **`upl_sema.c` (análisis semántico)** → Codegen C99 con **`#line`** |
| **Validación estática** | Delegada en gran parte a `gcc` | Detección en `uplc` de incompatibilidades de tipo, redeclaraciones y asignación a variables inmutables (`archivo:linea:col: error:`), deteniendo build con exit `1` (`--allow-sema-errors` opcional) |
| **Depuración en fuente** | Errores/breakpoints en `.c` generado | Directivas **`#line <linea> "<archivo.upl>"`** emitidas en `upl_codegen.c` para GDB/LLDB/VS Code |
| **Interoperabilidad C/C++** | Solo `embed "c"` hacia dentro | Flag **`--emit-header`** que genera cabeceras `.h` limpias (`#ifndef`, `extern "C"`, prototipos exactos) |
| **Servidor LSP** | No incluido | **`tools/upl_lsp.c` → `bin/upl_lsp.exe`** (JSON-RPC 2.0 sobre `stdin/stdout`, `initialize` / `didOpen` / `didChange` / `publishDiagnostics` / `shutdown` / `exit`) |
| **CLI `uplc`** | Flujo básico de compilación | Añadidos `help/ayuda`, `check/verificar`, `fmt/formatear [-w]`, `repl`, `stats` (omitiendo bloques raw), `list/modulos`, `languages/lenguajes`, `doctor/info/estado`, `--emit-header`, `--allow-sema-errors` |
| **Seguridad en compilador** | Uso puntual de `strcat` | Sustitución por `safe_append()`, buffers acotados y terminación nula explícita en `mark_mod_loaded()`. `gcc -O2 -Wall` → **0 warnings** |
| **Biblioteca estándar (`modules/std/`)** | 17 módulos | **23 archivos `.upl` sin dependencias externas** (+6 nuevos: `str`, `vec`, `log`, `cli`, `regex`, `http`) |
| **Gestor `upl_pm`** | `v2.x` | **`v3.0.0`** con **26/26 módulos SHA-256** en `upl.lock` |
| **Extensión IDE** | `upl-lang-2.4.0.vsix` (`36,1 KB`) | **`upl-lang-3.0.0.vsix` (`37,6 KB`)**, instalada y sincronizada en Antigravity IDE y VS Code |

---

## 2. Inventario técnico actual (`bin/`, `compiler/`, `tools/`, `modules/`)

### 2.1 Binarios verificados en `bin/`
- `uplc.exe` (`462,994 bytes`) — compilador/transpilador principal a C99 + análisis semántico + `--emit-header` + `#line`.
- `upl_lsp.exe` (`409,955 bytes`) — servidor de lenguaje JSON-RPC 2.0 (`stdin/stdout`).
- `upl_pm.exe` (`470,834 bytes`) — gestor de paquetes y verificación SHA-256 (`v3.0.0`).
- `c2upl.exe` (`290,635 bytes`) — transpilador de C99 hacia `.upl`.
- `upl_supervisor.exe` (`279,097 bytes`) — utilidad de supervisión.
- `cpu_runner.dll` (`90,825 bytes`) — biblioteca auxiliar de ejecución.

### 2.2 Componentes del compilador (`compiler/`)
- `lexer.h` / `lexer.c` — tokenizador UTF-8 multilingüe (13 idiomas) y aislamiento de bloques crudos (`embed`/`incrustar`).
- `upl_arena.h` / `upl_arena.c` — asignador de arena para el AST.
- `upl_ast.h` / `upl_ast.c` — definición y constructores de nodos AST con `line` y `column`.
- `upl_parser.h` / `upl_parser.c` — parser descendente recursivo + Pratt parsing para precedencia de operadores.
- `upl_sema.h` / `upl_sema.c` — *(nuevo en `v3.0.0`)* tabla de símbolos por ámbitos, detección de redeclaraciones, control de inmutabilidad (`let` vs `let mut`), validación básica de tipos y lista estructurada de diagnósticos (`UplSemaDiag`) compartida con `upl_lsp`.
- `upl_codegen.h` / `upl_codegen.c` — backend C99 con ejecución LIFO de `defer`/`posponer`, soporte `comp3`, directivas `#line` y `upl_codegen_emit_header()`.
- `main.c` — CLI unificado, ingesta políglota (`convert_polyglot_source`), integración de `upl_sema` y `--emit-header`.

### 2.3 Biblioteca estándar (`modules/std/`, 23 módulos)
- **Estructuras y memoria:** `str`, `vec`, `dict`, `option`, `result`, `ring`, `slab`, `memory`.
- **Sistema y concurrencia:** `io`, `fs`, `time`, `log`, `cli`, `threads`, `sync`, `channel`.
- **Datos, red y cálculo:** `json`, `regex`, `http`, `net`, `crypto`, `math`, `tensor`.

---

## 3. Verificación realizada

1. **Suite maestra `cmd /c test.bat`:** **8/8 suites completadas (0 fallos)**:
   - `[1/8]` Lexer (`6/6`)
   - `[2/8]` Parser / AST (`6/6`)
   - `[3/8]` COMP-3 BCD decimal exacto (`4/4`)
   - `[4/8]` Preprocesador / sanitizador de código fuente
   - `[5/8]` Compilación binaria end-to-end (`uplc.exe`) + `defer`/`posponer` LIFO
   - `[6/8]` `c2upl.exe`
   - `[7/8]` Módulos (`test_crypto.upl`, `test_channel.upl`, etc.)
   - `[8/8]` `upl_pm.exe` — **26/26 módulos verificados con SHA-256**
2. **Pruebas específicas `v3.0.0`:**
   - **Directivas `#line`:** verificadas en `examples\demo_ecosistema_c.upl` (`#line 11`, `#line 60`, `#line 62`, ...).
   - **Cabecera C/C++ (`--emit-header`):** verificada generando `extern "C"` e *include guards* sobre `examples\demo_ecosistema_c.upl`.
   - **Gate semántico (`upl_sema.c`):** devuelve código `1` y diagnóstico exacto `archivo:linea:col: error:` ante incompatibilidad de tipo; `--allow-sema-errors` permite omitir cuando se requiere.
   - **LSP (`bin\upl_lsp.exe`):** ciclo JSON-RPC 2.0 completo verificado (`initialize` → `didOpen` → `publishDiagnostics` → `shutdown` → `exit`, código `0`).
   - **Multilingüe e ingesta:** `test_v300_multilang.upl` (`FR`, `RU`, `ZH`, `JA`, `KO`), `test_v300_wave2.upl` (`AR`, `HI`) e ingesta Ruby/COBOL/Pascal.
3. **Aplicaciones reales compiladas con `uplc.exe --emit-c`:**
   - **`NeuroAMP`** (`neuroamp.exe`, `~9,0 MB` RAM en operación).
   - **`NeuroMeter`** (`neurometer.exe` / `neurometer_guard.exe`).
   - **`NeuroShell v0.6`**, **`NeuroFiles v0.1`**, **`NeuroTasks v0.1`** (`66 KB / 53 KB / 52 KB` en disco; `NeuroShell_upl.exe` medido en `10,8 MB` RAM frente a `627–736 MB` del shell de Windows 11).

---

## 4. Hoja de ruta técnica pendiente (`v3.1+`)

### Prioridad alta (alto impacto, bajo/medio esfuerzo)
1. **Validación estática de `own` / `move` (use-after-move)** dentro de `compiler/upl_sema.c`.
2. **Declaraciones FFI nativas (`extern "C" fn ...`)** en parser y codegen, y ampliación de primitivas en `std/io` y `std/fs` para reducir el uso de `embed "c"`.
3. **Conectar `bin/upl_lsp.exe`** como cliente LSP activo dentro de `extensions/upl-vscode/` (subrayado en tiempo real al editar `.upl`).
4. **Subcomandos unificados:** `uplc test` (ejecución automática de bloques de prueba con *sanitizers*) y `uplc build --target <win-x64|linux-x64|wasm32>`.
5. **Sanitizers y fuzzing:** integrar `-fsanitize=address,undefined` en `test.sh` / CI y un *harness* de fuzzing para `lexer.c` y `upl_parser.c`.
6. **Guía de referencia del lenguaje** (`docs/LANGUAGE_REFERENCE.md`) orientada a desarrolladores externos (sintaxis canónica, `struct`, `Result`, `own`/`move`/`defer`, proyecto multi-archivo).

### Prioridad media / larga duración
7. **Monomorfización de genéricos** (`vec<T>`, `option<T>`, `result<T, E>`).
8. **Interfaz `Allocator` explícita** en `std/vec`, `std/dict` y `std/str` (compatible con `UPL_Arena` / `std/slab` para entornos embebidos).
9. **Red y datos de producción:** bindings FFI sobre **Schannel / OpenSSL / mbedTLS** (`std/tls`), **SQLite3** (`std/db`) y *event loop* portable (**IOCP / epoll / kqueue**).
10. **Integración de `c2upl`** como librería interna para importación directa de cabeceras `.h`.
11. **Opciones de largo plazo:** backend nativo opcional (`QBE` / `LLVM IR`), `comptime` general, compilación incremental por grafo de dependencias y tipos refinados/contratos estáticos.


---

## Autoría y Registro de Propiedad Intelectual

**Autor y Arquitecto:** José Manuel Moreno (*Noxferion*)  
Esta obra (`UPL+ v3.0.0`) conserva íntegramente su **registro de propiedad intelectual previo**, manteniendo todos los derechos morales y de autoría originales del proyecto *Universal Polyglot Layer (UPL)* sobre su arquitectura, diseño y evolución.
