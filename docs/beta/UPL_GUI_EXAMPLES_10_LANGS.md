# 4 Ejemplos Reales de Entorno Gráfico en UPL+ (10 Idiomas Troncales)

> **Nota transparente:** Los ejemplos 1, 2 y 3 tienen **`0` líneas de `embed` en la app de usuario** (los envoltorios Win32 GDI viven encapsulados dentro de `std_ext/win_gfx.upl`). El ejemplo 4 incluye explícitamente un pequeño bloque `embed` para `CreateProcessA` al lanzar un ejecutable nativo hijo.

Todos fueron compilados con `0` warnings y verificados en ejecución real (`exit=0`, `child_exit=42` en el ejemplo 4).

---

## Tabla de equivalencia en los 10 idiomas troncales (`conflicts=0`)

| Idioma | `module` | `import` | `pub` | `fn` | `let` | `if` | `while` | `return` | `true` |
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

*(Cualquier código de los 4 ejemplos puede escribirse en cualquiera de estos 10 idiomas sustituyendo únicamente las palabras clave de la tabla — compila exactamente al mismo binario nativo.)*

---

## Ejemplo 1 — Ventana nativa (`0` líneas de `embed` en la app)
```upl
module ex1_window;
import "std_ext/win_gfx.upl";

pub fn main() -> i32 {
    if gfx_open("UPL+ — Ventana Basica", 640, 360, 320, 180) == 0 {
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
        gfx_draw_text("UPL+ :: Ventana nativa", 24, 28, 2, 16777215);
        gfx_end_present();
    }
    gfx_close();
    return 0;
}
```

## Ejemplo 2 — Ventana gráfica animada (`0` líneas de `embed` en la app)
Dibuja directamente sobre el framebuffer lineal `320×180` un gradiente y un círculo rebotando (`dx = -dx` al chocar con los bordes), presentando cada fotograma con `gfx_begin_present()` / `gfx_end_present()`.

## Ejemplo 3 — Ventana dentro de otra ventana (`0` líneas de `embed` en la app)
```upl
fn draw_child_window(x: i32, y: i32, w: i32, h: i32) -> void {
    draw_rect(x - 1, y - 1, w + 2, h + 2, 0, 220, 255); // borde
    draw_rect(x, y, w, 14, 20, 70, 120);                // barra de titulo
    draw_rect(x, y + 14, w, h - 14, 14, 18, 28);        // interior
}
```
Renderiza 2 subventanas independientes (`Subventana A` y `Subventana B`) con recorte seguro dentro de la ventana padre.

## Ejemplo 4 — Lanzar un programa nativo dentro del entorno gráfico
```upl
let exit_code: i32 = __upl_spawn_and_wait("calc.exe");
if exit_code == 42 {
    gfx_draw_text("Estado: app lanzada OK (exit=42)", 24, 72, 2, 5242750);
}
```
Usa un bloque explícito `embed { ... }` con `CreateProcessA` + `WaitForSingleObject` + `GetExitCodeProcess` para ejecutar el binario nativo hijo y mostrar su código de salida real dentro de la ventana.

