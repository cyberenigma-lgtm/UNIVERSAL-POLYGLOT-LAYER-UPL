# UPL+ v3.0.0 — Linguaggio di Sistema e Compilatore Poliglotta

UPL+ compila 13 dialetti lessicali umani e oltre 20 linguaggi sorgente in ANSI C99 nativo, senza garbage collector né dipendenze esterne.

## Caratteristiche principali

- Lexer UTF-8 con supporto per 13 lingue umane
- Analisi semantica rigorosa (`upl_sema.c`) e direttive `#line`
- Generazione header C/C++ (`--emit-header`) e server LSP (`upl_lsp.exe`)
- 23 moduli standard senza dipendenze e 26/26 SHA-256 (`upl_pm`)
- Estensione VS Code / Antigravity (`upl-lang-3.1.0.vsix`)

## Avvio rapido

```bash
uplc new my_app
uplc check my_app/src/main.upl
uplc run my_app/src/main.upl
uplc --emit-c my_app/src/main.upl
uplc --emit-header my_app/src/main.upl -o module.h
```

## Verifica

`8/8` suite superate (`0` errori), `41/41` file `NeuroOS-Pure-UPL` verificati, `0` blocchi su `200` file `.upl`.

---
Full manual: [`../MANUAL_UPL_COMPLETO.md`](../MANUAL_UPL_COMPLETO.md) | Language switcher: [`INDEX.md`](INDEX.md)
