# UPL+ v3.0.0 — システムプログラミング言語 & ポリグロットコンパイラ

UPL+ は 13 の自然言語方言と 20 以上のソース言語を、GC なし・外部依存なしのネイティブ ANSI C99 へコンパイルします。

## 主な機能

- 13 の自然言語に対応する UTF-8 レキサ
- 厳密な意味解析（`upl_sema.c`）と `#line` デバッグ対応
- C/C++ ヘッダ生成（`--emit-header`）と LSP サーバ（`upl_lsp.exe`）
- 外部依存ゼロの 23 標準モジュールと 26/26 SHA-256 検証（`upl_pm`）
- VS Code / Antigravity 拡張機能（`upl-lang-3.1.0.vsix`）

## クイックスタート

```bash
uplc new my_app
uplc check my_app/src/main.upl
uplc run my_app/src/main.upl
uplc --emit-c my_app/src/main.upl
uplc --emit-header my_app/src/main.upl -o module.h
```

## 検証結果

`8/8` テストスイート成功（`0` 失敗）、`NeuroOS-Pure-UPL` `41/41` 成功、`200` 件の `.upl` 監査でハング `0` 件。

---
Full manual: [`../MANUAL_UPL_COMPLETO.md`](../MANUAL_UPL_COMPLETO.md) | Language switcher: [`INDEX.md`](INDEX.md)
