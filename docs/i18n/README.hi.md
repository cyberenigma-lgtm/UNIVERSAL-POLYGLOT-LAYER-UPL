# UPL+ v3.0.0 — सिस्टम प्रोग्रामिंग भाषा और पॉलीग्लॉट कंपाइलर

UPL+ 13 मानव भाषा बोलियों और 20+ स्रोत भाषाओं को बिना गार्बेज कलेक्टर और बिना बाहरी निर्भरता के नेटिव ANSI C99 में संकलित करता है।

## मुख्य विशेषताएँ

- 13 मानव भाषाओं के लिए UTF-8 लेक्सर
- सख्त सिमेंटिक विश्लेषण (`upl_sema.c`) और `#line` डिबग मैपिंग
- C/C++ हेडर जनरेशन (`--emit-header`) और LSP सर्वर (`upl_lsp.exe`)
- 23 शून्य-निर्भरता मानक मॉड्यूल और 26/26 SHA-256 सत्यापन (`upl_pm`)
- VS Code / Antigravity एक्सटेंशन (`upl-lang-3.1.0.vsix`)

## त्वरित शुरुआत

```bash
uplc new my_app
uplc check my_app/src/main.upl
uplc run my_app/src/main.upl
uplc --emit-c my_app/src/main.upl
uplc --emit-header my_app/src/main.upl -o module.h
```

## सत्यापन

`8/8` टेस्ट सूट सफल (`0` विफलता), `41/41` `NeuroOS-Pure-UPL` फ़ाइलें सत्यापित, `200` `.upl` फ़ाइलों के ऑडिट में `0` हैंग।

---
Full manual: [`../MANUAL_UPL_COMPLETO.md`](../MANUAL_UPL_COMPLETO.md) | Language switcher: [`INDEX.md`](INDEX.md)
