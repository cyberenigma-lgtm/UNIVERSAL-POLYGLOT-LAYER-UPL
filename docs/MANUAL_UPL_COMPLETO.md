> 🌐 **Idiomas / Languages:** [EN](i18n/README.en.md) · [ES](i18n/README.es.md) · [FR](i18n/README.fr.md) · [NL](i18n/README.nl.md) · [DE](i18n/README.de.md) · [IT](i18n/README.it.md) · [PT](i18n/README.pt.md) · [RU](i18n/README.ru.md) · [ZH](i18n/README.zh.md) · [JA](i18n/README.ja.md) · [KO](i18n/README.ko.md) · [AR](i18n/README.ar.md) · [HI](i18n/README.hi.md) · [Índice](i18n/INDEX.md)

# Manual Completo de UPL+ (`v3.0.0`)

Guía de referencia técnica para crear software nativo en **UPL+ (Universal Polyglot Layer)** — tanto en **Modo Nativo (UPL Core)** como en **Modo Políglota** (ingesta de 20+ lenguajes fuente y 13 idiomas humanos convergiendo a un único AST y código C99 nativo).

> **Estado:** documentación local (`v3.0.0`). Todos los ejemplos y comandos corresponden al compilador verificado `bin\uplc.exe`.

---

## 1. Identidad y Filosofía

UPL+ resuelve un problema concreto: combinar un núcleo de sistemas pequeño, determinista y sin recolector de basura con la capacidad de absorber código heredado o módulos escritos en otros lenguajes hacia un mismo binario nativo.

- **Modo Nativo (`UPL Core`):** sintaxis canónica limpia (EN/ES), verificada por `upl_sema.c`, con `defer` LIFO, aritmética decimal exacta `comp3(p, s)` y transpilación a C99 con directivas `#line`.
- **Modo Políglota:** el frontend `convert_polyglot_source()` y el lexer UTF-8 (13 idiomas) traducen código de otros lenguajes/idiomas al **mismo AST** antes de pasar por `upl_sema.c` y `upl_codegen.c`.
  - Por extensión de archivo (`.rb`, `.py`, `.c`, `.cob`, `.pas`, `.rs`, `.go`, `.js`, etc.).
  - Por dialecto léxico humano (EN, ES, FR/BE, NL/BE, DE, IT, PT, RU, ZH, JA, KO, AR, HI).
  - Por bloques crudos explícitos (`embed "c" { ... }` / `incrustar "c" { ... }`, `asm { ... }`).

---

## 2. Puesta en Marcha (De cero a tu primer binario)

### Estructura de proyecto

```text
mi_proyecto/
├── src/
│   └── main.upl        # Punto de entrada
├── modules/            # Módulos propios del proyecto
├── tests/              # Pruebas
├── upl.json            # Manifiesto de proyecto
└── .gitignore          # Ignora *.exe, *.o, *.upl.c, *.upl.h
```

Además, `upl_pm.exe` gestiona el archivo `upl.lock` con las firmas **SHA-256** de los módulos verificados (`26/26` en el repositorio principal).

### Comandos básicos y avanzados

| Comando | Uso |
|---|---|
| `uplc new <nombre>` / `uplc init <nombre>` | Crea la estructura inicial del proyecto |
| `uplc run <archivo.upl>` | Compila y ejecuta en un solo paso |
| `uplc check <archivo.upl>` | Valida léxico, sintaxis y semántica |
| `uplc fmt <archivo.upl> [-w]` | Formatea código fuente |
| `uplc repl` | Consola interactiva |
| `uplc --emit-c <archivo.upl>` | Emite C99 con directivas `#line` para GDB/LLDB/VS Code |
| `uplc --emit-header <archivo.upl> -o mod.h` | Emite cabecera C/C++ (`#ifndef`, `extern "C"`) |
| `uplc --allow-sema-errors ...` | Omite el bloqueo estricto de `upl_sema` durante migraciones |
| `uplc audit <archivo.upl>` | Auditoría estática |
| `uplc test` | Ejecuta pruebas |
| `uplc stats <archivo.upl>` | Métricas de tokens/líneas (omitiendo bloques raw) |
| `uplc languages` / `uplc list` / `uplc doctor` | Idiomas soportados, módulos y diagnóstico del entorno |
| `upl_pm.exe` | Verifica integridad SHA-256 de `upl.lock` |
| `upl_lsp.exe` | Servidor LSP JSON-RPC 2.0 (`completion`, `hover`, `publishDiagnostics`) |

### Depuración real en GDB / LLDB / VS Code

`uplc` emite automáticamente `#line <num> "<ruta.upl>"` en el `.c` generado. Al compilar el C99 resultante con `-g`, los puntos de ruptura y trazas de error apuntan al archivo `.upl` original.

---

## 3. El Lenguaje Completo (`UPL Core`)

### 3.1 Variables e inmutabilidad

```upl
let x: i32 = 10;       // Inmutable: upl_sema bloquea cualquier reasignación
let mut n: i32 = 0;    // Mutable
n = n + 1;
```

### 3.2 Sistema de tipos

- **Enteros con signo:** `i8`, `i16`, `i32`, `i64`
- **Enteros sin signo:** `u8`, `u16`, `u32`, `u64`, `usize`
- **Punto flotante:** `f32`, `f64`
- **Otros:** `bool`, `str`, `void`
- **Punteros y arreglos:** `*T`, `[T; N]`
- **Decimal exacto financiero (BCD):** `comp3(precision, escala)` (sin errores de redondeo IEEE-754)

### 3.3 Control de flujo y funciones

Equivalentes canónicos `EN` / `ES`: `fn`/`funcion`, `return`/`retornar`, `if`/`si`, `else`/`sino`, `while`/`mientras`, `for`/`para`, `match`/`segun`, `defer`/`posponer`, `pub`/`publico`.

```upl
pub fn fib(n: i32) -> i32; // Declaración adelantada soportada en v3.0.0

pub fn fib(n: i32) -> i32 {
    if n <= 1 {
        return n;
    }
    return fib(n - 1) + fib(n - 2);
}
```

### 3.4 Estructuras, visibilidad e interoperabilidad C/C++

```upl
pub struct UplMutex {
    pub id: u64,
    pub inicializado: bool,
    pub canario: u32,
}
```

- **Hacia dentro (`embed "c"`):** integra librerías Win32/POSIX/C99 directamente.
- **Hacia fuera (`--emit-header`):** exporta firmas públicas con `extern "C"` e *include guards* para consumir módulos UPL+ desde C, C++, Python (`ctypes`) o Rust (`bindgen`).

### 3.5 Gestión de memoria determinista (sin GC)

- **`defer` / `posponer`:** ejecuta limpieza de recursos en orden estricto **LIFO** al salir del bloque.
- **Asignadores de sistema:** módulos `std/memory`, `std/slab`, `std/ring` y `UPL_Arena` del propio compilador para evitar asignaciones dinámicas innecesarias.

### 3.6 Manejo de errores

- Módulos `std/option` y `std/result` para representar ausencia de valor y fallos explícitos sin excepciones ocultas.

---

## 4. Guía de Absorción Políglota

UPL+ soporta **13 idiomas humanos** en el lexer (`EN`, `ES`, `FR/BE`, `NL/BE`, `DE`, `IT`, `PT`, `RU`, `ZH`, `JA`, `KO`, `AR`, `HI`) y **20+ lenguajes fuente** en `convert_polyglot_source()` (incluyendo C/C++, Python, Rust, Go, Java, C#, JS/TS, Ruby `.rb`, Perl, PHP, Lua, COBOL, Fortran, Pascal/Delphi, BASIC/VB, Ada, Lisp/Scheme, Prolog, ASM, SQL, JSON/YAML/TOML).

| Origen | Ejemplo de entrada / patrón | Salida en el compilador |
|---|---|---|
| **UPL Core (EN)** | `pub fn add(a: i32, b: i32) -> i32 { return a + b; }` | AST canónico → C99 |
| **UPL Core (ES)** | `publico funcion add(a: i32, b: i32) -> i32 { retornar a + b; }` | AST canónico → C99 |
| **Python / Ruby / JS / Go / Rust** | Archivo fuente `.py`, `.rb`, `.js`, `.go`, `.rs` | `convert_polyglot_source()` → AST → C99 |
| **COBOL / Pascal / Fortran / SQL** | Archivo heredado / `comp3(10, 2)` | AST / runtime `upl_comp3.h` → C99 |
| **C / C++ / ASM** | Bloques `embed "c" { ... }` o `asm { ... }` | Pasado íntegro al backend C99 |

---

## 5. Biblioteca Estándar (`modules/std/` — 23 módulos sin dependencias)

| Categoría | Módulos | Propósito |
|---|---|---|
| **Estructuras y memoria** | `str`, `vec`, `dict`, `option`, `result`, `ring`, `slab`, `memory` | Cadenas, contenedores, errores explícitos, buffers circulares y arenas/slabs |
| **Sistema y concurrencia** | `io`, `fs`, `time`, `log`, `cli`, `threads`, `sync`, `channel` | E/S, archivos, reloj, logging, argumentos CLI, hilos, mutex y canales MPSC |
| **Red, datos y cálculo** | `net`, `http`, `json`, `regex`, `crypto`, `math`, `tensor` | Sockets, HTTP, JSON, expresiones regulares, SHA-256/CRC32C, matemáticas y tensores |

---

## 6. Arquitecturas y Proyectos Reales en UPL+

| Tipo de software | Proyecto real verificado | Notas técnicas |
|---|---|---|
| **Herramientas de escritorio / Shell Windows 11** | `NeuroShell v0.6`, `NeuroFiles`, `NeuroTasks` | Binarios de `52–66 KB`; `NeuroShell_upl.exe` opera en `~10,8 MB` RAM frente a `627–736 MB` del shell estándar de Windows 11 |
| **Servidor de red y streaming 24/7** | `NeuroAMP` (Noxferion Radio) | Servidor HTTP/SHOUTcast nativo operando en `~9,0 MB` RAM |
| **Motores gráficos y monitorización** | `DVTRGA`, `NEURO-GFX`, `Neuro-OS-Desktop`, `NeuroMeter` | Verificados con `uplc.exe v3.0.0` (`exit=0`) |
| **Sistema Operativo / Bare-metal** | `NeuroOS-Pure-UPL` | **41/41 archivos `.upl` verificados (`0 FAIL`)** con `uplc.exe v3.0.0` |
| **Software financiero / cálculo exacto** | Runtime `comp3` + `tests/test_comp3.c` | Aritmética decimal BCD sin errores de redondeo binario |


---

## Autoría y Registro de Propiedad Intelectual

**Autor y Arquitecto:** José Manuel Moreno (*Noxferion*)  
Esta obra (`UPL+ v3.0.0`) conserva íntegramente su **registro de propiedad intelectual previo**, manteniendo todos los derechos morales y de autoría originales del proyecto *Universal Polyglot Layer (UPL)* sobre su arquitectura, diseño y evolución.
