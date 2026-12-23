> 🌐 **Idiomas / Languages:** [EN](i18n/README.en.md) · [ES](i18n/README.es.md) · [FR](i18n/README.fr.md) · [NL](i18n/README.nl.md) · [DE](i18n/README.de.md) · [IT](i18n/README.it.md) · [PT](i18n/README.pt.md) · [RU](i18n/README.ru.md) · [ZH](i18n/README.zh.md) · [JA](i18n/README.ja.md) · [KO](i18n/README.ko.md) · [AR](i18n/README.ar.md) · [HI](i18n/README.hi.md) · [Índice](i18n/INDEX.md)

# UPL+ (Universal Polyglot Layer) `v3.0.0`

**Licencia / License:** Apache License 2.0 (Open Core) — Autoría y especificación técnica registradas en **SafeCreative** (`https://www.safecreative.org`).

[![License: Apache 2.0](https://img.shields.io/badge/License-Apache%202.0-blue.svg)](LICENSE)
[![SafeCreative Protected](https://img.shields.io/badge/SafeCreative-Obra%20Protegida-blue.svg)](https://www.safecreative.org)

**UPL+ es una herramienta hecha mediante inteligencia artificial bajo dirección, arquitectura y auditoría humana.**

> *"La tecnología debe adaptarse al ser humano, no al revés. UPL+ busca eliminar las barreras del idioma y entre lenguajes de programación, permitiendo crear software nativo de alto rendimiento desde distintos idiomas y sintaxis."*

---

## ¿Qué es UPL+?

**UPL+** es un lenguaje de programación de sistemas y un compilador/transpilador políglota que genera código **ANSI C99 nativo y limpio**, sin máquinas virtuales, sin recolector de basura (*Garbage Collector*) y sin dependencias externas.

1. **Programación en tu lengua nativa (13 idiomas humanos):** Su tokenizador UTF-8 admite palabras clave en **Español, Inglés, Francés, Alemán, Italiano, Portugués, Neerlandés, Ruso, Chino, Japonés, Coreano, Árabe e Hindi**. Todos convergen al mismo AST y compilan al mismo binario nativo.
2. **Absorción políglota (20+ lenguajes fuente):** Permite programar en el núcleo nativo (**UPL Core**) o ingerir código de más de 20 lenguajes (C/C++, Rust, Go, Python, JS/TS, Ruby, COBOL, Fortran, Pascal, PHP, Lua, SQL, ASM, etc.) hacia un ejecutable nativo común.
3. **Seguridad determinista y precisión exacta:** Incorpora análisis semántico estático (`upl_sema.c`), control de inmutabilidad (`let` vs `let mut`), limpieza automática LIFO (`defer`/`posponer`), asignadores (`std/memory`, `std/slab`, `std/ring`) y aritmética decimal exacta nativa (`comp3(p, s)` BCD).

---

## Arquitectura y Herramientas Incluidas (`v3.0.0`)

La *toolchain* está escrita en ANSI C99 (`gcc -O2 -Wall` con **0 warnings**):

* **`uplc` (Compilador / Transpilador):** Lexer UTF-8 multilingüe, parser Pratt + descendente recursivo con terminación garantizada (`0` cuelgues), analizador semántico estricto (`upl_sema.c`), backend C99 con directivas `#line` para depuración nativa en GDB/LLDB/VS Code y flag `--emit-header` para generar cabeceras `.h` (`extern "C"`).
* **`upl_lsp` (Servidor de Lenguaje):** Servidor JSON-RPC 2.0 (`stdin/stdout`) con `initialize`, `didOpen`, `didChange`, `completion`, `hover` y `publishDiagnostics`, endurecido con límite de `4 MB` en `Content-Length`, conectado a la extensión de VS Code / Antigravity ([`upl-lang-3.1.0.vsix`](extensions/upl-vscode/upl-lang-3.1.0.vsix)).
* **`upl_pm` (Gestor de Paquetes):** Verificación criptográfica mediante `upl.lock` (**26/26 módulos certificados SHA-256**).
* **`c2upl`:** Transpilador inverso de C99 hacia código `.upl`.
* **Biblioteca Estándar (`modules/std/`):** **23 módulos sin dependencias externas** (`str`, `vec`, `dict`, `option`, `result`, `ring`, `slab`, `memory`, `io`, `fs`, `time`, `log`, `cli`, `threads`, `sync`, `channel`, `json`, `regex`, `http`, `net`, `crypto`, `math`, `tensor`).

---

## Inicio Rápido

### 1. Comandos básicos del CLI
```bash
# Crear un proyecto nuevo con src/main.upl, modules/, tests/, upl.json y .gitignore
uplc new mi_proyecto

# Verificar léxico, sintaxis y reglas semánticas
uplc check src/main.upl

# Compilar y ejecutar directamente
uplc run src/main.upl

# Formatear código fuente
uplc fmt -w src/main.upl

# Abrir consola interactiva
uplc repl
```

### 2. Comandos avanzados e interoperabilidad C/C++
```bash
# Emitir código C99 con directivas #line para depuración en fuente
uplc --emit-c src/main.upl

# Generar cabecera .h limpia con include guards y extern "C"
uplc --emit-header src/main.upl -o modulo.h

# Verificar integridad SHA-256 de módulos y estado del entorno
upl_pm verify
uplc doctor
```

---

## Ejemplos (sintaxis verificada en `v3.0.0`)

### Ejemplo A — Español nativo
```upl
pub fn main() -> i32 {
    let base: i32 = 1000;
    let mut total: i32 = base + 210;
    posponer {
        // limpieza LIFO determinista al salir del bloque
    }
    retornar total;
}
```

### Ejemplo B — Precisión decimal exacta (`comp3`) y funciones públicas
```upl
pub fn calcular_tarifa(base: i32, factor: i32) -> i32 {
    let fijo: i32 = 100;
    return (base * factor) + fijo;
}
```

---

## ¿Qué puedes construir con UPL+? (Estado real verificado)

| Dominio | Estado actual | Detalles técnicos y casos probados |
| :--- | :--- | :--- |
| **Utilidades de Escritorio y CLI** | **Listo y probado** | Binarios de ~52–66 KB y bajo consumo (`NeuroShell v0.6` en **~10,8 MB RAM** frente a `627–736 MB` del shell estándar de Windows 11). |
| **Servidores y Microservicios 24/7** | **Listo y probado** | Sockets y búferes en anillo (`NeuroAMP` operando 24/7 en **~9,0 MB RAM**). |
| **Motores Gráficos 2D / Bajo Nivel** | **Listo y probado** | Verificado en `NEURO-GFX`, `DVTRGA` y `Neuro-OS-Desktop`. |
| **Sistemas Operativos / *Bare-Metal*** | **Listo y probado** | `NeuroOS-Pure-UPL`: **41/41 archivos `.upl` verificados (`0` fallos)**. |
| **Software Financiero y Legado** | **Listo y probado** | Aritmética decimal exacta `comp3` (BCD) e ingesta de COBOL/SQL/Pascal. |
| **Juegos 3D Complejos / AAA** | **Vía `embed "c"`** | Requiere enlazar librerías externas como SDL, Raylib, OpenGL o Vulkan. |
| **Genéricos / `extern "C"` / TLS nativo** | **En hoja de ruta (`v3.1+`)** | Monomorfización `vec<T>`, operador `?`, target `wasm32` y `std/tls` sobre Schannel/OpenSSL. |

---

## Verificación en Producción Real

* **Suite interna (`test.bat`):** **`8 / 8` suites pasadas (`0` fallos)** y **`26 / 26` módulos SHA-256**.
* **`NeuroOS-Pure-UPL` (SO):** **`41 / 41`** archivos verificados (`0` fallos).
* **Repositorios gráficos/ASM/escritorio:** `NeuroMeter` (`5/5`), `DVTRGA` (`1/1`), `MultiLang-ASM` (`1/1`), `MultiLang-ASM-Kids` (`1/1`), `NEURO-GFX` (`1/1`), `Neuro-OS-Desktop` (`1/1`), `Sovereign-Apps-Suite` (`7/7`), `Neuro-VideoGen-UPL` (`2/2`), `NeuroBlox_3D_UPL` (`1/1`), `NeuroShell/Files/Tasks` (`3/3`).
* **Auditoría de estrés (`audit_all.py`, timeout 3 s/archivo):** **`0` cuelgues (`HANG`)** en **200 archivos `.upl`**.
* **Compilación (`uplc.exe`, `upl_lsp.exe`):** `0 warnings` bajo `gcc -O2 -Wall -Wextra`.

---

## Documentación adicional

* [`docs/DOSIER_TECNICO_UPL_v3.0.0.md`](docs/DOSIER_TECNICO_UPL_v3.0.0.md) — Inventario técnico y comparativa `v2.x → v3.0.0`.
* [`docs/MANUAL_UPL_COMPLETO.md`](docs/MANUAL_UPL_COMPLETO.md) — Manual completo en 6 bloques.
* [`docs/LANGUAGE_REFERENCE.md`](docs/LANGUAGE_REFERENCE.md) — Guía rápida de sintaxis canónica.


---

## Autoría y Registro de Propiedad Intelectual

**Autor y Arquitecto:** José Manuel Moreno (*Noxferion*)  
Esta obra (`UPL+ v3.0.0`) conserva íntegramente su **registro de propiedad intelectual previo**, manteniendo todos los derechos morales y de autoría originales del proyecto *Universal Polyglot Layer (UPL)* sobre su arquitectura, diseño y evolución.
