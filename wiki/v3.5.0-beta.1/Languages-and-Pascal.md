# 10 Human Languages & Pascal Absorption (`pas2upl`)

[← Home](Home.md)

## Canonical 10-Language Core (`conflicts = 0`)
All 10 languages map to the exact same AST via `upl_i18n_10.h` (`O(log N)` binary search):

| Lang | `module` | `import` | `pub` | `fn` | `let` | `if` | `else` | `while` | `return` | `true` |
|---|---|---|---|---|---|---|---|---|---|---|
| EN | `module` | `import` | `pub` | `fn` | `let` | `if` | `else` | `while` | `return` | `true` |
| ES | `modulo` | `importar` | `publico` | `funcion` | `sea` | `si` | `sino` | `mientras` | `devolver` | `verdadero` |
| FR | `module` | `importer` | `public` | `fonction` | `soit` | `si` | `sinon` | `tantque` | `retourner` | `vrai` |
| PT | `modulo` | `importar` | `publico` | `funcao` | `seja` | `se` | `senao` | `enquanto` | `retorne` | `verdadeiro` |
| DE | `modul` | `importieren` | `oeffentlich` | `funktion` | `lass` | `wenn` | `sonst` | `solange` | `zurueck` | `wahr` |
| RU | `модуль` | `импорт` | `публичный` | `функция` | `пусть` | `если` | `иначе` | `пока` | `вернуть` | `истина` |
| ZH | `模块` | `导入` | `公开` | `函数` | `令` | `如果` | `否则` | `当` | `返回` | `真` |
| KO | `모듈` | `가져오기` | `공개` | `함수` | `변수` | `만약` | `아니면` | `동안` | `반환` | `참` |
| JA | `モジュール` | `インポート` | `公開` | `関数` | `変数` | `もし` | `そうでなければ` | `の間` | `戻す` | `真` |
| HI | `मॉड्यूल` | `आयात` | `सार्वजनिक` | `फलन` | `मान` | `यदि` | `अन्यथा` | `जबतक` | `लौटाएं` | `सत्य` |

## Structured Pascal Frontend (`pas2upl.exe`)
Translates a real structured subset of classic Pascal (`program`, `var`, `function`, `procedure`, `begin`/`end`, `:=`, `if/then/else`, `while/do`, `for..to/downto`, `div`, `mod`, `and`, `or`, `not`, `shl`, `shr`, `<>`, `result :=`, `Name :=`, `exit`, `halt`, `writeln`, `{ }`, `(* *)`, `//`) directly into canonical `.upl`:

```powershell
pas2upl.exe program.pas program.upl
upl_x64_direct.exe program.upl program.exe     # Windows PE32+
upl_elf64_direct.exe program.upl program.elf   # Linux ELF64
upl_wasm_direct.exe program.upl program.wasm   # WebAssembly
upl_bin_direct.exe program.upl program.bin     # Bare-Metal flat
```

## Bit-for-Bit Isomorphism (`33 / 33`)
The same program written in all **10 human languages + absorbed Pascal** produces identical `.text` bytes across all three emitters:

```text
[ISO] PE32+ .text CRC32=0x4FC57970 | ELF64 .text CRC32=0xA8BE23FE | WASM CRC32=0x70E86AC0
[PASS] Z2: Isomorphism 10 languages + Pascal (PE/ELF/WASM) -> 33/33 (100.000%)
```

