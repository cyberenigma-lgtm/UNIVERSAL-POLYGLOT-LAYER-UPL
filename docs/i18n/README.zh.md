# UPL+ v3.0.0 — 系统编程语言与多语言编译器

UPL+ 将 13 种人类语言词法方言和 20+ 种源语言编译为原生 ANSI C99，无垃圾回收器、无外部依赖。

## 核心特性

- 支持 13 种人类语言的 UTF-8 词法分析器
- 严格语义分析（`upl_sema.c`）与 `#line` 调试映射
- C/C++ 头文件生成（`--emit-header`）与 LSP 服务（`upl_lsp.exe`）
- 23 个零依赖标准模块与 26/26 SHA-256 校验（`upl_pm`）
- VS Code / Antigravity 扩展（`upl-lang-3.1.0.vsix`）

## 快速开始

```bash
uplc new my_app
uplc check my_app/src/main.upl
uplc run my_app/src/main.upl
uplc --emit-c my_app/src/main.upl
uplc --emit-header my_app/src/main.upl -o module.h
```

## 验证结果

`8/8` 测试套件通过（`0` 失败），`41/41` `NeuroOS-Pure-UPL` 文件通过，审计 `200` 个 `.upl` 文件 `0` 挂起。

---
Full manual: [`../MANUAL_UPL_COMPLETO.md`](../MANUAL_UPL_COMPLETO.md) | Language switcher: [`INDEX.md`](INDEX.md)
