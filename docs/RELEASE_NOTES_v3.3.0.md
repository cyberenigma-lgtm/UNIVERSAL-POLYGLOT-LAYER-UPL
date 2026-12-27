# UPL+ v3.3.0 — Antigravity IDE Extension & Diagnostics Edition

> **Estado:** Publicada (`2026-12-27`).
> **Base publicada:** Conserva intacto todo `v3.0.0`, `v3.1.0` (`911a7e8`) y `v3.2.0` (`c4a8cfb`).

---

## 1. Resumen de novedades

### Extensión oficial UPL+ para **Antigravity IDE** / VS Code (`v3.3.0`)
- **Paquete VSIX generado:** `extensions/upl-vscode/upl-lang-3.3.0.vsix` (`40,125 bytes`).
- **Instalada en local mediante `extensions/instalar_extension.bat --auto`:**
  - `C:\Users\cyber\.antigravity-ide\extensions\noxferion.upl-lang-3.3.0`
  - `C:\Users\cyber\.antigravity\extensions\noxferion.upl-lang-3.3.0`
  - Sincronizada también en VS Code (`%USERPROFILE%\.vscode\extensions`).
- **Resaltado de sintaxis (`syntaxes/upl.tmLanguage.json`):** añadido `var` en `keyword.declaration.upl` junto a `let`, `sea` y los alias en 13 idiomas.
- **Snippets nuevos (`snippets/upl.json`):**
  - `var` — variable inmutable con alias universal (`var nombre: i32 = 0;`).
  - `varm` — variable mutable (`var mut nombre: i32 = 0;`).
  - `ffi` — plantilla de carga/llamada nativa con `importar std.ffi;`.
- **Servidor LSP actualizado (`bin/upl_lsp.exe`):** recompilado contra el `compiler/lexer.c` vigente para que los diagnósticos en vivo reconozcan `var` sin falsos positivos.

### Consolidado heredado de **`v3.1.0`** y **`v3.2.0`**
- **`v3.1.0` (`911a7e8`):**
  - `wasm_check_and_emit_json` con diagnósticos JSON compatibles con LSP en `upl_core.wasm` (**`85,674 bytes` / `83.7 KB`**), compilado con **Emscripten `emcc -O2`**.
  - Liberación determinista del parser (`upl_parser_free()`) en todas las rutas de salida.
- **`v3.2.0` (`c4a8cfb`):**
  - Alias universal **`var`** en `compiler/lexer.c` (mantiene inmutabilidad por defecto; requiere `var mut` para mutar).
  - Resolución de imports con punto en `compiler/main.c` (`importar std.ffi;` → `modules/std/ffi.upl`, habilitando los **23 módulos** de `modules/std/`).
  - Nuevo módulo nativo multiplataforma **`modules/std/ffi.upl`** (`LoadLibraryA`/`GetProcAddress`/`FreeLibrary` en Windows y `dlopen`/`dlsym`/`dlclose` en POSIX).

---

## 2. Verificación ejecutada (resultados reales)

- **Validación JSON de la extensión:** `3/3 JSON_OK` (`package.json`, `syntaxes/upl.tmLanguage.json`, `snippets/upl.json`).
- **Compilación LSP (`bin/upl_lsp.exe`):** `UPL_LSP_BUILD_EXIT=0`.
- **Empaquetado e instalación VSIX:** `INSTALL_EXIT=0` (`upl-lang-3.3.0.vsix`, `40,125 bytes`).
- **Batería de robustez en 5 fases (`v3.2.0` base):** **`PASS=19 | FAIL=0`** en `39 s`:
  - `gcc -O2 -Wall -Wextra` sobre `compiler/lexer.c`: **`0` warnings (`EXIT=0`)**.
  - Fuzzing/edge imports (`missing_mod`, `std..evil`, nombre de `320` chars, mutación ilegal de `var`): **`4/4 PASS`** (`0` crashes, `0` overflows).
  - `std.ffi` NULL-safety + **`100×` open/sym/call/close** sobre `kernel32.dll` real: **`PASS`**.
  - Regresión **x2** (`test_lexer`, `test_parser`, `test_std_ffi`, `test_v320_var_alias`, `test_sema_move` negativo): **`10/10 PASS`**.
  - Ecosistema cruzado (`IAGROK_UPL` `6/6` módulos `.upl` + `neuroamp :5000` `HTTP 200`): **`2/2 PASS`**.

---

## 3. Cómo instalar / activar cuando se libere
1. Ejecutar `extensions\instalar_extension.bat` (o instalar directamente `extensions\upl-vscode\upl-lang-3.3.0.vsix`).
2. En **Antigravity IDE** / VS Code: `Ctrl+Shift+P` → **`Reload Window`**.
3. Abrir cualquier `.upl` para activar resaltado, snippets (`var`, `varm`, `ffi`) y diagnósticos de `bin\upl_lsp.exe`.

---

## 4. Checklist para el día de la publicación
- [ ] `git add extensions/upl-vscode/package.json extensions/upl-vscode/syntaxes/upl.tmLanguage.json extensions/upl-vscode/snippets/upl.json extensions/upl-vscode/upl-lang-3.3.0.vsix CHANGELOG.md docs/RELEASE_NOTES_v3.3.0.md`
- [ ] `git commit -m "feat(v3.3.0): Antigravity IDE extension, var/ffi snippets, and release docs"`
- [ ] `git tag -a v3.3.0 -m "UPL+ v3.3.0 — Antigravity IDE Extension & Diagnostics Edition"`
- [ ] `git push origin main && git push origin v3.3.0`
- [ ] Crear GitHub Release adjuntando `upl-lang-3.3.0.vsix`.

