> 🌐 **Idiomas / Languages:** [EN](i18n/README.en.md) · [ES](i18n/README.es.md) · [FR](i18n/README.fr.md) · [NL](i18n/README.nl.md) · [DE](i18n/README.de.md) · [IT](i18n/README.it.md) · [PT](i18n/README.pt.md) · [RU](i18n/README.ru.md) · [ZH](i18n/README.zh.md) · [JA](i18n/README.ja.md) · [KO](i18n/README.ko.md) · [AR](i18n/README.ar.md) · [HI](i18n/README.hi.md) · [Índice](i18n/INDEX.md)

# UPL+ Language Reference (`v3.0.0`)

Guía concisa de la sintaxis canónica de **UPL+** (English / Español) para empezar en 2 minutos.

---

## 1. Primer proyecto

```powershell
uplc new mi_proyecto
uplc run mi_proyecto/src/main.upl
```

`uplc new` crea:
- `src/main.upl` (punto de entrada)
- `modules/`, `tests/`
- `upl.json` (manifiesto)
- `.gitignore`

---

## 2. Funciones y tipos base

Tipos primitivos: `i8`, `i16`, `i32`, `i64`, `u8`, `u16`, `u32`, `u64`, `usize`, `f32`, `f64`, `bool`, `str`, `void`, `comp3(p, s)`.

```upl
pub fn sum(a: i32, b: i32) -> i32 {
    return a + b;
}

funcion suma(a: i32, b: i32) -> i32 {
    retornar a + b;
}
```

---

## 3. Variables, mutabilidad y verificación semántica

- `let x: i32 = 10;` → **inmutable** (`upl_sema` detiene la compilación si intentas reasignar `x = 20;`).
- `let mut count: i32 = 0;` → **mutable**.
- `upl_sema` comprueba compatibilidad básica de tipos, redeclaraciones en el mismo ámbito e inmutabilidad antes de invocar a `gcc`.
- Escape opcional para migraciones heredadas: `--allow-sema-errors`.

---

## 4. Control de flujo y `defer` (limpieza LIFO)

```upl
fn demo() -> i32 {
    let mut n: i32 = 0;
    while n < 5 {
        n = n + 1;
    }
    defer {
        // se ejecuta siempre en orden LIFO al salir del bloque
    }
    return n;
}
```

Equivalentes bilingües: `if`/`si`, `else`/`sino`, `while`/`mientras`, `for`/`para`, `match`/`segun`, `defer`/`posponer`, `return`/`retornar`.

---

## 5. Interoperabilidad con C y C++

### Usar código C nativo desde UPL+
```upl
embed "c" {
    #include <stdio.h>
}

pub fn main() -> i32 {
    embed "c" {
        printf("Hola desde UPL+\n");
    }
    return 0;
}
```

### Exponer funciones UPL+ hacia C / C++ (`--emit-header`)
```powershell
uplc --emit-header modulo.upl -o modulo.h
uplc --emit-c modulo.upl -o modulo.c
```

Genera una cabecera con `#ifndef`, `#include <stdint.h>/<stddef.h>/<stdbool.h>` y `extern "C" { ... }` para enlazar desde C, C++, Python (`ctypes`) o Rust (`bindgen`).

---

## 6. Depuración real con `#line`

`uplc` emite automáticamente directivas `#line <linea> "<archivo.upl>"` en el C99 generado, permitiendo depurar y ver trazas de error con referencia directa al `.upl` original en GDB, LLDB o VS Code.

---

## 7. Comandos principales del CLI

| Comando | Descripción |
|---|---|
| `uplc new <dir>` / `uplc init <dir>` | Crea estructura inicial de proyecto |
| `uplc run <archivo.upl>` | Compila y ejecuta en un solo paso |
| `uplc check <archivo.upl>` | Verifica léxico, sintaxis y semántica |
| `uplc fmt <archivo.upl> [-w]` | Formatea código fuente |
| `uplc --emit-c <archivo.upl>` | Emite C99 con `#line` |
| `uplc --emit-header <archivo.upl>` | Emite cabecera C/C++ (`.h`) |
| `uplc audit <archivo.upl>` | Auditoría estática |
| `uplc test` | Ejecuta la suite de pruebas |
| `uplc stats <archivo.upl>` | Estadísticas del archivo fuente |
| `uplc languages` | Lista los 13 idiomas léxicos soportados |
| `uplc doctor` | Verifica compilador y entorno |
| `upl_lsp.exe` | Servidor LSP (`initialize`, `didOpen`, `didChange`, `completion`, `hover`, `publishDiagnostics`) |

---

## 8. Biblioteca estándar (`modules/std/`)

`io`, `fs`, `str`, `vec`, `dict`, `option`, `result`, `ring`, `slab`, `memory`, `time`, `log`, `cli`, `threads`, `sync`, `channel`, `json`, `regex`, `http`, `net`, `crypto`, `math`, `tensor`.


---

## Autoría y Registro de Propiedad Intelectual

**Autor y Arquitecto:** José Manuel Moreno (*Noxferion*)  
Esta obra (`UPL+ v3.0.0`) conserva íntegramente su **registro de propiedad intelectual previo**, manteniendo todos los derechos morales y de autoría originales del proyecto *Universal Polyglot Layer (UPL)* sobre su arquitectura, diseño y evolución.
