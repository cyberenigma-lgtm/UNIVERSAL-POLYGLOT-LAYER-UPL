# Complete Syllabus & CLI Reference — UPL+

## 1. Your first UPL+ file
```upl
module calc;

pub fn add(a: i32, b: i32) -> i32 {
    return a + b;
}

pub fn main() -> i32 {
    let x: i32 = add(20, 22);
    return x; // exit=42
}
```
```bash
uplc run calc.upl
uplc build calc.upl -o calc.exe
```

## 2. Real `uplc` subcommands and options
| Command | Purpose |
|---|---|
| `check`, `verificar <file.upl>` | Lex, parse, and AST check without invoking GCC |
| `run`, `ejecutar <file.upl>` | Compile and run |
| `build`, `compilar <file.upl>` | Build native binary / `.dll` / `.so` / `.wasm` / C99 |
| `test`, `probar [file]` | Run the test suite or a specific `.upl` file |
| `absorb`, `absorber <file> [-o]` | Emit a `.upl` wrapper from supported languages |
| `migrate`, `migrar`, `c2upl <src.c>` | Convert C99 source to `.upl` |
| `fmt`, `formatear <file.upl> [-w]` | Formatter (4-space indent) |
| `audit`, `auditar <file.upl> [--format sarif]` | Static analysis with SARIF output |
| `stats <file.upl>` | File metrics |
| `repl` | Interactive REPL |
| `init <project>` / `init-game <name>` | Project / 2D-3D templates |
| `list`, `modulos` | List modules in `modules/` |
| `languages`, `lenguajes`, `langs` | List all 13 UTF-8 human languages |
| `doctor`, `info`, `estado` | Check environment (`gcc`, `clang`, runtime, stdlib) |
| `pm`, `pkg` | Module manager (`upl_pm`) |

Options: `-o <out>`, `-t/--target bin|c|wasm32`, `-c/--emit-c`, `--emit-header`, `--allow-sema-errors`, `--dump-ast`, `--dump-tokens`, `-h/--help`, `-v/--version`.

## 3. All 13 UTF-8 human languages in `uplc`
| Code | Language | Core keywords |
|---|---|---|
| `[EN]` | English | `fn, let, if, else, while, for, return, match, own, move` |
| `[ES]` | Español | `funcion, sea, si, sino, mientras, para, retornar, segun, propio, mover` |
| `[FR]` | Français/Belge | `fonction, soit, si, sinon, tantque, pour, retourner, selon, propre, deplacer` |
| `[NL]` | Nederlands/Belge | `functie, laat, als, anders, terwijl, voor, retourneer, keuze, eigen, verplaats` |
| `[DE]` | Deutsch | `funktion, lass, wenn, sonst, solange, fuer, zurueck, auswahl, besitz, bewege` |
| `[IT]` | Italiano | `funzione, se, altrimenti, mentre, per, ritorna, struttura, modulo, importa` |
| `[PT]` | Português | `funcao/função, se, senao, enquanto, para, retorne, estrutura, modulo` |
| `[RU]` | Русский | `функция, пусть, если, иначе, пока, для, вернуть, выбор, владеть, переместить` |
| `[ZH]` | 中文 | `函数, 令, 如果, 否则, 当, 循环, 返回, 匹配, 独占, 移动` |
| `[JA]` | 日本語 | `関数, 変数, もし, そうでなければ, の間, 繰り返し, 戻す, 一致, 所有, 移動` |
| `[KO]` | 한국어 | `함수, 변수, 만약, 아니면, 동안, 반복, 반환, 매치, 소유, 이동` |
| `[AR]` | العربية | `دالة, متغير, اذا, والا, طالما, لكل, ارجاع, وحدة, استيراد, عام` |
| `[HI]` | हिन्दी | `फलन, मान, यदि, अन्यथा, जबतक, केलिए, लौटाएं, मॉड्यूल, आयात` |

## 4. Compatibility with other languages (honest scope)
- **C / C++:** real, direct interoperability (ANSI C99, `embed { ... }`, `--emit-header`, `.dll`/`.so`).
- **Other languages:** `absorb` and `c2upl` help wrap or convert source files into `.upl`, but do **not** replace the full compiler or runtime of Rust, C++, Java, Go, C#, or Python.

## 5. Learning syllabus (6 modules)
1. Getting started (`doctor`, `init`, `run`, `build`).
2. Multilingual syntax (`let`/`mut`, types, `if`/`else`/`while`, `as`/`como`).
3. Structs, pointers `*T`, arrays, and modular `import`.
4. Quality & tooling (`check`, `fmt`, `stats`, `audit --format sarif`, `repl`).
5. Real interoperability (`embed`, `--emit-header`, `.dll`/`.so`, `c2upl`, `absorb`).
6. CPU systems projects (pure zero-`embed` math, concurrency, and compiler engineering).

