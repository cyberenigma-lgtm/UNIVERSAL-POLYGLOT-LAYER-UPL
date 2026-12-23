# UPL+ v3.0.0 — Systeemtaal en Polyglotte Compiler

UPL+ compileert 13 menselijke lexicale dialecten en 20+ brontalen naar native ANSI C99 zonder garbage collector en zonder externe afhankelijkheden.

## Belangrijkste functies

- UTF-8 lexer met ondersteuning voor 13 talen
- Strikte semantische analyse (`upl_sema.c`) en `#line`-richtlijnen
- C/C++-header generatie (`--emit-header`) en LSP-server (`upl_lsp.exe`)
- 23 standaardmodules zonder afhankelijkheden en 26/26 SHA-256 (`upl_pm`)
- VS Code / Antigravity-extensie (`upl-lang-3.1.0.vsix`)

## Snelstart

```bash
uplc new my_app
uplc check my_app/src/main.upl
uplc run my_app/src/main.upl
uplc --emit-c my_app/src/main.upl
uplc --emit-header my_app/src/main.upl -o module.h
```

## Verificatie

`8/8` testsuites geslaagd (`0` fouten), `41/41` `NeuroOS-Pure-UPL`-bestanden geverifieerd, `0` vastlopers in `200` `.upl`-bestanden.

---
Full manual: [`../MANUAL_UPL_COMPLETO.md`](../MANUAL_UPL_COMPLETO.md) | Language switcher: [`INDEX.md`](INDEX.md)
