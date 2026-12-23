# UPL+ v3.0.0 — Langage Système et Compilateur Polyglotte

UPL+ compile 13 dialectes lexicaux humains et plus de 20 langages sources vers du C99 ANSI natif, sans ramasse-miettes ni dépendances externes.

## Fonctionnalités clés

- Lexer UTF-8 prenant en charge 13 langues humaines
- Analyse sémantique stricte (`upl_sema.c`) et directives `#line`
- Génération d'en-têtes C/C++ (`--emit-header`) et serveur LSP (`upl_lsp.exe`)
- 23 modules standard sans dépendances et 26/26 modules SHA-256 (`upl_pm`)
- Extension VS Code / Antigravity (`upl-lang-3.1.0.vsix`)

## Démarrage rapide

```bash
uplc new my_app
uplc check my_app/src/main.upl
uplc run my_app/src/main.upl
uplc --emit-c my_app/src/main.upl
uplc --emit-header my_app/src/main.upl -o module.h
```

## Vérification

`8/8` suites réussies (`0` échec), `41/41` fichiers `NeuroOS-Pure-UPL` vérifiés, `0` blocage sur `200` fichiers `.upl` audités.

---
Full manual: [`../MANUAL_UPL_COMPLETO.md`](../MANUAL_UPL_COMPLETO.md) | Language switcher: [`INDEX.md`](INDEX.md)
