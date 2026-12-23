# UPL+ v3.0.0 — Linguagem de Sistemas e Compilador Poliglota

UPL+ compila 13 dialetos lexicais humanos e mais de 20 linguagens fonte para ANSI C99 nativo, sem garbage collector e sem dependências externas.

## Principais recursos

- Lexer UTF-8 com suporte para 13 idiomas humanos
- Análise semântica estrita (`upl_sema.c`) e diretivas `#line`
- Geração de cabeçalhos C/C++ (`--emit-header`) e servidor LSP (`upl_lsp.exe`)
- 23 módulos padrão sem dependências e 26/26 SHA-256 (`upl_pm`)
- Extensão VS Code / Antigravity (`upl-lang-3.1.0.vsix`)

## Início rápido

```bash
uplc new my_app
uplc check my_app/src/main.upl
uplc run my_app/src/main.upl
uplc --emit-c my_app/src/main.upl
uplc --emit-header my_app/src/main.upl -o module.h
```

## Verificação

`8/8` suítes aprovadas (`0` falhas), `41/41` arquivos `NeuroOS-Pure-UPL` verificados, `0` travamentos em `200` arquivos `.upl`.

---
Full manual: [`../MANUAL_UPL_COMPLETO.md`](../MANUAL_UPL_COMPLETO.md) | Language switcher: [`INDEX.md`](INDEX.md)
