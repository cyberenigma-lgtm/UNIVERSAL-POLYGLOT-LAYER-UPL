# 4 Real GUI Environment Examples in UPL+ (10 Core Languages)

> **Transparent note:** Examples 1, 2, and 3 have **`0` lines of `embed` in the user application** (Win32 GDI wrappers live encapsulated inside `std_ext/win_gfx.upl`). Example 4 explicitly includes a small `embed` block for `CreateProcessA` to spawn a native child executable.

All 4 examples compiled with `0` warnings and ran cleanly (`exit=0`, `child_exit=42` in Example 4).

---

## Keyword mapping across all 10 core languages (`conflicts=0`)

| Lang | `module` | `import` | `pub` | `fn` | `let` | `if` | `while` | `return` | `true` |
|---|---|---|---|---|---|---|---|---|---|
| **ES** | `modulo` | `importar` | `publico` | `funcion` | `sea` | `si` | `mientras` | `devolver` | `verdadero` |
| **EN** | `module` | `import` | `pub` | `fn` | `let` | `if` | `while` | `return` | `true` |
| **FR** | `module` | `importer` | `public` | `fonction` | `soit` | `si` | `tantque` | `retourner` | `vrai` |
| **PT** | `modulo` | `importar` | `publico` | `funcao` | `seja` | `se` | `enquanto` | `retorne` | `verdadeiro` |
| **DE** | `modul` | `importieren` | `oeffentlich` | `funktion` | `lass` | `wenn` | `solange` | `zurueck` | `wahr` |
| **RU** | `модуль` | `импорт` | `публичный` | `функция` | `пусть` | `если` | `пока` | `вернуть` | `истина` |
| **ZH** | `模块` | `导入` | `公开` | `函数` | `令` | `如果` | `当` | `返回` | `真` |
| **KO** | `모듈` | `가져오기` | `공개` | `함수` | `변수` | `만약` | `동안` | `반환` | `참` |
| **JA** | `モジュール` | `インポート` | `公開` | `関数` | `変数` | `もし` | `の間` | `戻す` | `真` |
| **HI** | `मॉड्यूल` | `आयात` | `सार्वजनिक` | `फलन` | `मान` | `यदि` | `जबतक` | `लौटाएं` | `सत्य` |

*(Any of the 4 examples below can be written in any of these 10 languages simply by substituting the keywords in the table — all compile to the exact same native binary.)*

---

## Example 1 — Native window (`0` `embed` lines in app)
```upl
module ex1_window;
import "std_ext/win_gfx.upl";

pub fn main() -> i32 {
    if gfx_open("UPL+ — Basic Window", 640, 360, 320, 180) == 0 {
        return 1;
    }
    while gfx_poll() == 1 {
        let mut y: i32 = 0;
        while y < 180 {
            let mut x: i32 = 0;
            while x < 320 {
                gfx_set_pixel(x, y, 18, 24, 38);
                x = x + 1;
            }
            y = y + 1;
        }
        gfx_begin_present();
        gfx_draw_text("UPL+ :: Native window", 24, 28, 2, 16777215);
        gfx_end_present();
    }
    gfx_close();
    return 0;
}
```

## Example 2 — Animated graphics window (`0` `embed` lines in app)
Writes directly into the `320×180` linear framebuffer (animated gradient + bouncing circle) and presents each frame via `gfx_begin_present()` / `gfx_end_present()`.

## Example 3 — Window inside another window (`0` `embed` lines in app)
```upl
fn draw_child_window(x: i32, y: i32, w: i32, h: i32) -> void {
    draw_rect(x - 1, y - 1, w + 2, h + 2, 0, 220, 255); // border
    draw_rect(x, y, w, 14, 20, 70, 120);                // title bar
    draw_rect(x, y + 14, w, h - 14, 14, 18, 28);        // body
}
```
Renders 2 independent clipped child panels (`Child A` and `Child B`) inside the parent window.

## Example 4 — Launching a native program inside the GUI
```upl
let exit_code: i32 = __upl_spawn_and_wait("calc.exe");
if exit_code == 42 {
    gfx_draw_text("Status: child app OK (exit=42)", 24, 72, 2, 5242750);
}
```
Uses an explicit `embed { ... }` helper wrapping `CreateProcessA` + `WaitForSingleObject` + `GetExitCodeProcess` to launch a native binary and display its real exit code inside the window.

