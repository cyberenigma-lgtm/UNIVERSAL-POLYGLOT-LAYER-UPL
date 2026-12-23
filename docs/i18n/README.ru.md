# UPL+ v3.0.0 — Системный язык и полиглот-компилятор

UPL+ компилирует 13 лексических диалектов естественных языков и более 20 исходных языков в нативный ANSI C99 без сборщика мусора и внешних зависимостей.

## Основные возможности

- UTF-8 лексер с поддержкой 13 естественных языков
- Строгий семантический анализ (`upl_sema.c`) и директивы `#line`
- Генерация заголовков C/C++ (`--emit-header`) и LSP-сервер (`upl_lsp.exe`)
- 23 стандартных модуля без зависимостей и 26/26 SHA-256 (`upl_pm`)
- Расширение VS Code / Antigravity (`upl-lang-3.1.0.vsix`)

## Быстрый старт

```bash
uplc new my_app
uplc check my_app/src/main.upl
uplc run my_app/src/main.upl
uplc --emit-c my_app/src/main.upl
uplc --emit-header my_app/src/main.upl -o module.h
```

## Проверка

`8/8` наборов тестов пройдены (`0` сбоев), `41/41` файлов `NeuroOS-Pure-UPL` проверено, `0` зависаний на `200` файлах `.upl`.

---
Full manual: [`../MANUAL_UPL_COMPLETO.md`](../MANUAL_UPL_COMPLETO.md) | Language switcher: [`INDEX.md`](INDEX.md)
