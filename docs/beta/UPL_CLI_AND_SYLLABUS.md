# Temario Completo y Referencia CLI — UPL+

## 1. Primer archivo en UPL+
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

## 2. Subcomandos y opciones de `uplc`
| Comando | Descripción |
|---|---|
| `check`, `verificar <arch.upl>` | Análisis léxico, sintáctico y AST sin invocar GCC |
| `run`, `ejecutar <arch.upl>` | Compilar y ejecutar |
| `build`, `compilar <arch.upl>` | Compilar a binario / `.dll` / `.so` / `.wasm` / C99 |
| `test`, `probar [arch]` | Ejecutar suite o archivo `.upl` |
| `absorb`, `absorber <arch> [-o]` | Emitir envoltorio `.upl` desde lenguajes soportados |
| `migrate`, `migrar`, `c2upl <orig.c>` | Convertir C99 a `.upl` |
| `fmt`, `formatear <arch.upl> [-w]` | Formateador (4 espacios) |
| `audit`, `auditar <arch.upl> [--format sarif]` | Análisis estático con salida SARIF |
| `stats <arch.upl>` | Métricas del archivo |
| `repl` | Consola interactiva |
| `init <proyecto>` / `init-game <nom>` | Plantillas de proyecto / 2D-3D |
| `list`, `modulos` | Listar módulos en `modules/` |
| `languages`, `lenguajes`, `langs` | Listar los 13 idiomas humanos UTF-8 |
| `doctor`, `info`, `estado` | Comprobar entorno (`gcc`, `clang`, runtime, stdlib) |
| `pm`, `pkg` | Gestor de módulos (`upl_pm`) |

Opciones: `-o <salida>`, `-t/--target bin|c|wasm32`, `-c/--emit-c`, `--emit-header`, `--allow-sema-errors`, `--dump-ast`, `--dump-tokens`, `-h/--help`, `-v/--version`.

## 3. Los 13 idiomas humanos UTF-8 de `uplc`
| Código | Idioma | Palabras clave principales |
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

## 4. Compatibilidad con otros lenguajes (sin humo)
- **C / C++:** interoperabilidad directa y real (ANSI C99, `embed { ... }`, `--emit-header`, `.dll`/`.so`).
- **Otros lenguajes:** `absorb` y `c2upl` ayudan a envolver o convertir archivos hacia `.upl`, pero **no** sustituyen el compilador ni el runtime completo de Rust, C++, Java, Go, C# o Python.

## 5. Temario (6 módulos)
1. Primeros pasos (`doctor`, `init`, `run`, `build`).
2. Sintaxis multilingüe (`let`/`mut`, tipos, `if`/`else`/`while`, `as`/`como`).
3. Estructuras, punteros `*T`, arrays e `import` modular.
4. Calidad y herramientas (`check`, `fmt`, `stats`, `audit --format sarif`, `repl`).
5. Interoperabilidad real (`embed`, `--emit-header`, `.dll`/`.so`, `c2upl`, `absorb`).
6. Proyectos en CPU (matemáticas puras sin `embed`, concurrencia e ingeniería de compiladores).

