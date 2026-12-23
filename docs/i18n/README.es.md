# UPL+ v3.0.0 — Lenguaje de Sistemas y Compilador Políglota

UPL+ compila 13 dialectos léxicos humanos y más de 20 lenguajes fuente hacia ANSI C99 nativo, sin recolector de basura ni dependencias externas.

## Características principales

- Lexer UTF-8 con soporte para 13 idiomas humanos
- Análisis semántico estricto (`upl_sema.c`) y directivas `#line`
- Generación de cabeceras C/C++ (`--emit-header`) y servidor LSP (`upl_lsp.exe`)
- 23 módulos estándar sin dependencias y 26/26 módulos SHA-256 (`upl_pm`)
- Extensión VS Code / Antigravity (`upl-lang-3.1.0.vsix`)

## Inicio rápido

```bash
uplc new my_app
uplc check my_app/src/main.upl
uplc run my_app/src/main.upl
uplc --emit-c my_app/src/main.upl
uplc --emit-header my_app/src/main.upl -o module.h
```

## Verificación

`8/8` suites superadas (`0` fallos), `41/41` archivos de `NeuroOS-Pure-UPL` verificados y `0` cuelgues en `200` archivos `.upl` auditados.

---
Full manual: [`../MANUAL_UPL_COMPLETO.md`](../MANUAL_UPL_COMPLETO.md) | Language switcher: [`INDEX.md`](INDEX.md)
