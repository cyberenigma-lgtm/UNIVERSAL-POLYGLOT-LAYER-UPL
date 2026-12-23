# UPL+ v3.0.0 — Systems Programming Language & Polyglot Compiler

UPL+ compiles 13 human-language lexical dialects and 20+ source languages into native ANSI C99 with zero garbage collector and zero external dependencies.

## Key Features

- UTF-8 lexer supporting 13 human languages
- Strict semantic analyzer (`upl_sema.c`) and `#line` source mapping
- C/C++ header generation (`--emit-header`) and JSON-RPC LSP (`upl_lsp.exe`)
- 23 zero-dependency std modules and 26/26 SHA-256 verified packages (`upl_pm`)
- VS Code / Antigravity extension (`upl-lang-3.1.0.vsix`)

## Quick Start

```bash
uplc new my_app
uplc check my_app/src/main.upl
uplc run my_app/src/main.upl
uplc --emit-c my_app/src/main.upl
uplc --emit-header my_app/src/main.upl -o module.h
```

## Verification

`8/8` test suites passed (`0` failures), `41/41` `NeuroOS-Pure-UPL` files verified, `0` parser hangs across `200` audited `.upl` files.

---
Full manual: [`../MANUAL_UPL_COMPLETO.md`](../MANUAL_UPL_COMPLETO.md) | Language switcher: [`INDEX.md`](INDEX.md)
