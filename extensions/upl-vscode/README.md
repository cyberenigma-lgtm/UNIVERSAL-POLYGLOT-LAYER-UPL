# Extensión Oficial UPL (Universal Polyglot Layer) para VS Code y Antigravity IDE

Extensión de soporte de lenguaje para **Universal Polyglot Layer (UPL)**. Compatible con **Visual Studio Code**, **VSCodium** y **Antigravity IDE**.

## Características

- 🎨 **Coloreado de Sintaxis Completo (v2.3.0 - Sovereign Systems & Upstream Verification Edition):**
  - Soporte de sintaxis bilingüe (palabras clave en Inglés y Español: `fn`/`funcion`, `let`/`sea`, `import`/`importar`, `while`/`mientras`, `enum`/`enumeracion`, `match`/`segun`, `defer`/`diferir`/`posponer`).
  - **Palabras clave de ingeniería de sistemas v2.3.0:** `own`/`propio`, `move`/`mover`, `lock_rank`/`rango_bloqueo`, `shared`/`compartido`, `readonly`/`solo_lectura`.
  - Resaltado de decoradores de sistemas: `@snapshot`, `@baremetal`, `@pure`, `@hosted`, `@inline`, `@aligned`.
  - Tipos nativos de silicio: `i8`, `u8`, `i16`, `u16`, `i32`, `u32`, `i64`, `u64`, `usize`, `f32`, `f64`, `bool`, `str`, `comp3`.
  - Bloques de ensamblador y C inline: `asm { ... }` / `embed "c" { ... }`.
- ⚡ **Snippets de Código:**
  - `main` -> Genera la función principal de entrada.
  - `fn` -> Genera una función tipada.
  - `struct` -> Genera una estructura con tipado estático.
  - `own` -> Propiedad lineal con liberación determinista defer (v2.3.0).
  - `ring` -> Búfer circular acotado $O(1)$ (`std/ring`).
  - `slab` -> Asignador de superbloques alineados de 4 KB (`std/slab`).
  - `lock_rank` -> Mutex jerárquico anti-deadlock ABBA (`std/sync`).
  - `shared` -> Estructura compartida con inmutabilidad profunda garantizada (`shared readonly`).
  - `match` / `segun` -> Coincidencia de patrones determinista $O(1)$.
  - `defer` / `diferir` -> Ejecución diferida LIFO al salir del ámbito.
  - `comp3` -> Aritmética decimal financiera exacta (Packed Decimal BCD).
- ⚙️ **Auditoría y Trazabilidad Formal (`uplc audit`):**
  - Auditoría estática de fugas de memoria, descriptores de kernel Win32, inversión de locks y estado global compartido.
  - Emisión de informes estructurados en Markdown aptos para pull requests técnicos.

## Instalación en Visual Studio Code / Antigravity IDE

### Opción 1: Instalación directa desde archivo VSIX
Desde el menú de Extensiones (`...` -> **Install from VSIX...**), selecciona:
```
extensions/upl-vscode/upl-lang-2.3.0.vsix
```
O ejecuta en tu terminal:
```bash
antigravity-ide --install-extension extensions/upl-vscode/upl-lang-2.3.0.vsix
# En versiones previas de Antigravity CLI:
antigravity --install-extension extensions/upl-vscode/upl-lang-2.3.0.vsix
# O en Visual Studio Code:
code --install-extension extensions/upl-vscode/upl-lang-2.3.0.vsix
```

### Opción 2: Script de 1 clic (Windows)
Haz doble clic en:
```
extensions/instalar_extension.bat
```
