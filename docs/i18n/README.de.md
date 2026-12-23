# UPL+ v3.0.0 — Systemprogrammiersprache & Polyglotter Compiler

UPL+ kompiliert 13 menschliche Lexikaldialekte und über 20 Quellsprachen nach nativem ANSI C99 ohne Garbage Collector und ohne externe Abhängigkeiten.

## Hauptmerkmale

- UTF-8-Lexer für 13 menschliche Sprachen
- Strenge semantische Analyse (`upl_sema.c`) und `#line`-Direktiven
- C/C++-Header-Generierung (`--emit-header`) und LSP-Server (`upl_lsp.exe`)
- 23 abhängigkeitsfreie Standardmodule und 26/26 SHA-256 (`upl_pm`)
- VS Code / Antigravity-Erweiterung (`upl-lang-3.1.0.vsix`)

## Schnellstart

```bash
uplc new my_app
uplc check my_app/src/main.upl
uplc run my_app/src/main.upl
uplc --emit-c my_app/src/main.upl
uplc --emit-header my_app/src/main.upl -o module.h
```

## Verifizierung

`8/8` Testsuites bestanden (`0` Fehler), `41/41` `NeuroOS-Pure-UPL`-Dateien geprüft, `0` Hänger in `200` `.upl`-Dateien.

---
Full manual: [`../MANUAL_UPL_COMPLETO.md`](../MANUAL_UPL_COMPLETO.md) | Language switcher: [`INDEX.md`](INDEX.md)
