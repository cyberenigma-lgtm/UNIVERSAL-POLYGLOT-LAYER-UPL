# UPL+ Stage 3 — Núcleo Canónico de 10 Idiomas Humanos (`conflicts=0`)

> **BORRADOR DE ETAPA 3** — Paquete autocontenido, **sin código del SO ni imágenes privadas**.

## Objetivo
Garantizar que los **10 idiomas troncales** (`EN, ES, FR, PT, DE, RU, ZH, KO, JA, HI`) comparten **una sola tabla canónica de tokens**, con **cero colisiones entre conceptos distintos (`conflicts=0`)**, **cero choques con tipos/identificadores reservados** y **equivalencia C99 bit a bit** al compilar programas equivalentes.

## Tabla completa de equivalencias (`upl_i18n_10.h`)
| Idioma | `module` | `import` | `pub` | `fn` | `let` | `if` | `else` | `while` | `return` | `struct` | `true` | `false` | `as` | `embed` |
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

*(Nota honesta: el compilador principal `uplc` soporta 13 idiomas UTF-8; este paquete estandariza el núcleo verificado de 10 idiomas para `uplc_stage1` e invita a hablantes nativos a revisar los términos no latinos.)*

## Cómo reproducir la verificación completa (`10/10` + SHA-256 C99 idéntico)
```powershell
powershell -ExecutionPolicy Bypass -File verify_stage3.ps1
```

