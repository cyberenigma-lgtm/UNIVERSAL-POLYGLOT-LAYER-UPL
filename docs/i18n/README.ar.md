# UPL+ v3.0.0 — لغة برمجة أنظمة ومترجم متعدد اللغات

يقوم UPL+ بترجمة 13 لغة بشرية وأكثر من 20 لغة برمجة مصدرية إلى لغة ANSI C99 أصلية بدون جامع قمامة وبدون تبعيات خارجية.

## الميزات الرئيسية

- محلل معجمي UTF-8 يدعم 13 لغة بشرية
- تحليل دلالي صارم (`upl_sema.c`) وتوجيهات `#line`
- توليد ترويسات C/C++ (`--emit-header`) وخادم LSP (`upl_lsp.exe`)
- 23 وحدة قياسية بدون تبعيات و26/26 تحقق SHA-256 (`upl_pm`)
- إضافة VS Code / Antigravity (`upl-lang-3.1.0.vsix`)

## البدء السريع

```bash
uplc new my_app
uplc check my_app/src/main.upl
uplc run my_app/src/main.upl
uplc --emit-c my_app/src/main.upl
uplc --emit-header my_app/src/main.upl -o module.h
```

## التحقق

نجاح `8/8` مجموعات اختبار (`0` إخفاق)، والتحقق من `41/41` ملف في `NeuroOS-Pure-UPL`، و`0` توقف في `200` ملف `.upl`.

---
Full manual: [`../MANUAL_UPL_COMPLETO.md`](../MANUAL_UPL_COMPLETO.md) | Language switcher: [`INDEX.md`](INDEX.md)
