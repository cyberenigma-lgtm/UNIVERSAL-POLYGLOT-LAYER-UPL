# UPL+ — Release Notes (Stage 1: Clarity, Syllabus & GUI Examples)

> Focused on **full clarity, bilingual documentation (ES / EN), and real verified examples** — zero smoke, zero hype.

## What's included in this stage
- **Clear identity ([UPL_IDENTITY.en.md](UPL_IDENTITY.en.md) / [ES](UPL_IDENTITY.md)):** what UPL+ is, what it is for, what it was designed for, **what it is NOT**, what works today, and what does not yet.
- **Syllabus & CLI reference ([UPL_CLI_AND_SYLLABUS.en.md](UPL_CLI_AND_SYLLABUS.en.md) / [ES](UPL_CLI_AND_SYLLABUS.md)):** reproducible quick start with `calc.upl`, all real `uplc` subcommands and options, all **13 UTF-8 human languages**, and a 6-module learning path.
- **4 GUI examples in 10 core languages ([UPL_GUI_EXAMPLES_10_LANGS.en.md](UPL_GUI_EXAMPLES_10_LANGS.en.md) / [ES](UPL_GUI_EXAMPLES_10_LANGS.md)):** native window, animated graphics window, nested child windows, and native app launcher using the clean `gfx_*` API.

## Honest scope
- **Backend:** UPL+ emits readable **ANSI C99** and requires `gcc` in `PATH` to build the final native executable.
- **`embed` transparency:** in GUI examples 1–3, Win32 GDI wrappers live encapsulated inside `std_ext/win_gfx.upl` (`0` `embed` lines in the user app); example 4 explicitly uses an `embed` block for `CreateProcessA`.
- **Interoperability:** direct, real interop with C/C++ (`embed`, `--emit-header`, `.dll`/`.so`). `absorb` and `c2upl` help wrap or convert source files into `.upl`, but do not replace full compilers or runtimes for Rust, C++, Java, Go, C#, or Python.

## Quick start
```bash
git clone https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL.git
cd UNIVERSAL-POLYGLOT-LAYER-UPL
uplc doctor
uplc languages
uplc run calc.upl
```

*Author: Jose Manuel Moreno (Noxferion) — Built from zero in Spain.*

