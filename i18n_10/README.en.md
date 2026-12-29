# UPL+ Stage 3 — Canonical 10-Language Core (`conflicts=0`)

> **STAGE 3 DRAFT** — Self-contained package, **zero OS code, zero private images**.

## Goal
Ensure all **10 core human languages** (`EN, ES, FR, PT, DE, RU, ZH, KO, JA, HI`) share **one single canonical token table**, with **zero cross-concept collisions (`conflicts=0`)**, **zero collisions with reserved types/identifiers**, and **bit-for-bit identical emitted C99** across equivalent programs.

## Complete keyword equivalence table (`upl_i18n_10.h`)
| Lang | `module` | `import` | `pub` | `fn` | `let` | `if` | `else` | `while` | `return` | `struct` | `true` | `false` | `as` | `embed` |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| **EN** | `module` | `import` | `pub` | `fn` | `let` | `if` | `else` | `while` | `return` | `struct` | `true` | `false` | `as` | `embed` |
| **ES** | `modulo` | `importar` | `publico` | `funcion` | `sea` | `si` | `sino` | `mientras` | `devolver` | `estructura` | `verdadero` | `falso` | `como` | `incrustar` |
| **FR** | `module` | `importer` | `public` | `fonction` | `soit` | `si` | `sinon` | `tantque` | `retourner` | `structure` | `vrai` | `faux` | `comme` | `integrer` |
| **PT** | `modulo` | `importar` | `publico` | `funcao` | `seja` | `se` | `senao` | `enquanto` | `retorne` | `estrutura` | `verdadeiro` | `falso` | `como` | `embutir` |
| **DE** | `modul` | `importieren` | `oeffentlich` | `funktion` | `lass` | `wenn` | `sonst` | `solange` | `zurueck` | `struktur` | `wahr` | `falsch` | `als` | `einbetten` |
| **RU** | `модуль` | `импорт` | `публичный` | `функция` | `пусть` | `если` | `иначе` | `пока` | `вернуть` | `структура` | `истина` | `ложь` | `как` | `встроить` |
| **ZH** | `模块` | `导入` | `公开` | `函数` | `令` | `如果` | `否则` | `当` | `返回` | `结构` | `真` | `假` | `作为` | `嵌入` |
| **KO** | `모듈` | `가져오기` | `공개` | `함수` | `변수` | `만약` | `아니면` | `동안` | `반환` | `구조체` | `참` | `거짓` | `로` | `삽입` |
| **JA** | `モジュール` | `インポート` | `公開` | `関数` | `変数` | `もし` | `そうでなければ` | `の間` | `戻す` | `構造体` | `真` | `偽` | `型変換` | `埋込` |
| **HI** | `मॉड्यूल` | `आयात` | `सार्वजनिक` | `फलन` | `मान` | `यदि` | `अन्यथा` | `जबतक` | `लौटाएं` | `संरचना` | `सत्य` | `असत्य` | `केरूपमें` | `जोड़ें` |

*(Honest note: the main `uplc` compiler supports 13 UTF-8 human languages; this package standardizes the verified 10-language core for `uplc_stage1` and invites native speakers to review non-Latin keywords.)*

## Reproduce full verification (`10/10` + identical C99 SHA-256)
```powershell
powershell -ExecutionPolicy Bypass -File verify_stage3.ps1
```

