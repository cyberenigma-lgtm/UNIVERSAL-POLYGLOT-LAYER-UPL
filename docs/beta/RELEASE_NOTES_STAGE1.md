# UPL+ — Notas de Versión (Etapa 1: Claridad, Temario y Ejemplos GUI)

> Versión centrada en **claridad total, documentación bilingüe (ES / EN) y ejemplos reales verificables** — sin humo ni promesas vacías.

## Qué incluye esta etapa
- **Identidad clara ([UPL_IDENTITY.md](UPL_IDENTITY.md) / [EN](UPL_IDENTITY.en.md)):** qué es UPL+, para qué sirve, para qué fue diseñado, **qué NO es**, qué se puede hacer hoy y qué aún no.
- **Temario y referencia CLI ([UPL_CLI_AND_SYLLABUS.md](UPL_CLI_AND_SYLLABUS.md) / [EN](UPL_CLI_AND_SYLLABUS.en.md)):** inicio rápido real con `calc.upl`, todos los subcomandos y opciones de `uplc`, los **13 idiomas humanos UTF-8** y ruta de aprendizaje en 6 módulos.
- **4 ejemplos GUI en 10 idiomas ([UPL_GUI_EXAMPLES_10_LANGS.md](UPL_GUI_EXAMPLES_10_LANGS.md) / [EN](UPL_GUI_EXAMPLES_10_LANGS.en.md)):** ventana nativa, ventana gráfica animada, subventanas dentro de otra ventana y lanzador de programa nativo con API limpia `gfx_*`.

## Alcance honesto
- **Backend:** UPL+ emite **ANSI C99** legible y requiere `gcc` en el `PATH` para generar el ejecutable nativo.
- **Transparencia `embed`:** en los ejemplos GUI 1–3 los envoltorios Win32 GDI viven encapsulados dentro de `std_ext/win_gfx.upl` (`0` líneas de `embed` en la app de usuario); el ejemplo 4 usa explícitamente un bloque `embed` para `CreateProcessA`.
- **Interoperabilidad:** interoperabilidad directa con C/C++ (`embed`, `--emit-header`, `.dll`/`.so`). `absorb` y `c2upl` ayudan a envolver o convertir archivos hacia `.upl`, pero no sustituyen compiladores ni runtimes completos de Rust, C++, Java, Go, C# o Python.

## Inicio rápido
```bash
git clone https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL.git
cd UNIVERSAL-POLYGLOT-LAYER-UPL
uplc doctor
uplc languages
uplc run calc.upl
```

*Autor: Jose Manuel Moreno (Noxferion) — Built from zero in Spain.*

