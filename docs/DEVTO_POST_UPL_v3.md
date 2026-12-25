---
title: "I Compiled My Multilingual C99 Systems Compiler to 84 KB of WebAssembly (Try It Live)"
published: false
description: "UPL+ is a pure C99 systems language compiler with a UTF-8 lexer for 13 human languages, static use-after-move checks, COMP-3 BCD exact decimals, ASan/UBSan/LSan CI, and an 83.7 KB live WASM playground."
tags: showdev, compilers, c, webassembly
---

**Try the real compiler in your browser right now (zero install, 83.7 KB WASM):**  
https://cyberenigma-lgtm.github.io/UNIVERSAL-POLYGLOT-LAYER-UPL/

**GitHub Repository (Apache 2.0 Open Core):**  
https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL

---

## Why I Built UPL+

Most systems programming languages assume two things:

1. You think and write code in English.
2. You are willing to pull in gigabytes of toolchain infrastructure just to get a deterministic binary.

**UPL+ (Universal Polyglot Layer Plus)** is my answer: a small, auditable toolchain written in **pure ANSI C99** that compiles to clean C99 with zero virtual machine, zero garbage collector, and zero external runtime dependencies.

And yes — transparency matters: UPL+ is built using artificial intelligence under human direction, architecture, and audit.

---

## One AST, 13 Human Languages

UPL+'s UTF-8 lexer recognizes keywords in **13 human languages** (`EN`, `ES`, `FR/BE`, `NL/BE`, `DE`, `IT`, `PT`, `RU`, `ZH`, `JA`, `KO`, `AR`, `HI`). Every frontend converges to the **exact same AST and ANSI C99 output**:

**Spanish:**
```upl
funcion sumar(a: i32, b: i32) -> i32 {
    sea resultado: i32 = a + b;
    retornar resultado;
}

funcion principal() -> i32 {
    sea total: i32 = sumar(20, 22);
    retornar total;
}
```

**Japanese:**
```upl
関数 sumar(a: i32, b: i32) -> i32 {
    変数 resultado: i32 = a + b;
    戻す resultado;
}

関数 main() -> i32 {
    変数 total: i32 = sumar(20, 22);
    戻す total;
}
```

You can test both live in the [WASM Playground](https://cyberenigma-lgtm.github.io/UNIVERSAL-POLYGLOT-LAYER-UPL/) alongside **English**, **COMP-3 BCD (COBOL-style exact decimal)**, **`defer` LIFO cleanup**, **`extern "C"` FFI**, and a live **`use-after-move` security error**.

---

## Honest Scope: What Works Today vs. What's Next

I want to be straightforward about maturity — no inflated claims:

* **Full native compilation today:**
  * All 13 human languages → unified AST → `upl_sema` → ANSI C99 (`gcc`/`clang`)
  * Bidirectional C/C++ interop (`extern "C" fn`, `--emit-header`, `c2upl`)
  * Exact packed decimal arithmetic (`comp3(precision, scale)` BCD runtime, 4/4 tests passing under ASan/UBSan/LSan)
  * Source-level `#line` debugging directives for GDB/LLDB/VS Code
  * Opt-in `--anti-debug` / `--hardened` mode (strips `#line` + `-s` + debugger & `Dr0–Dr3` hardware breakpoint checks on Windows / `TracerPid` on Linux)
  * Zero-dependency JSON-RPC 2.0 LSP server (`upl_lsp`) + VS Code `.vsix` extension (`v3.0.0`)
  * SHA-256 package verifier (`upl_pm`: `26/26` certified modules)
* **Structural ingestion today (`uplc absorb`):**
  * `uplc absorb <file>` accepts 20+ extensions (`.py`, `.rs`, `.go`, `.cob`, `.pas`, `.rb`, `.sql`, etc.) via `convert_polyglot_source()`. For C/C++, it wraps full compilable code; for the others, it currently generates a structured `.upl` migration module with extracted counts (lines/functions/types) rather than transpiling full function bodies yet.

---

## Verified Metrics (Reproducible on Windows & Linux)

Run `pwsh examples/demo_completa_upl.ps1` yourself after building:

```text
Absorcion = 4/4 (m.py, m.rs, m.cob, m.c -> AST & check OK)
Fuente .upl: 1,345 B -> C99 .c: 4,065 B -> Binario strip: 54,272 B (-81.7%)
Protecciones PE: HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT
Seguridad (use-after-move): PASS (bloqueado con exit=1)
uplc audit: 100.0% cobertura determinista, 0 fugas, PASSED
upl_pm verify: 26/26 modulos SHA-256 certificados
```

And on Linux CI (`ubuntu-latest`), **AddressSanitizer + UndefinedBehaviorSanitizer + LeakSanitizer** run on every push. Adding LSan immediately caught a real 21-byte token retention leak in `upl_parser.c` — fixed with `upl_parser_free()` — and now runs clean with zero leaks and zero warnings.

LibFuzzer harnesses are included in `tests/fuzz_lexer.c` and `tests/fuzz_parser.c`.

---

## Real Footprint on My Machine

Because it compiles straight to native C99 with default hardening (`-fstack-protector-strong`, `-D_FORTIFY_SOURCE=2`, ASLR/PIE, NX/DEP):

* **`upl_core.wasm` (the compiler itself in the browser):** `85,674 bytes` (`83.7 KB`)
* **Stripped CLI binary (`quickstart_30s.upl`):** `54,272 bytes` (`53.0 KB`)
* **`NeuroShell` (lightweight Win32 desktop shell built with UPL+):** `~10.9 MB` RAM (vs. `~626 MB` for Windows 11's default shell stack)
* **`NeuroAMP` (24/7 streaming radio server):** `~8.5 MB` RAM

---

## Try It & Break It

1. **Browser (no install):** https://cyberenigma-lgtm.github.io/UNIVERSAL-POLYGLOT-LAYER-UPL/
2. **Release `v3.0.0` & VS Code `.vsix`:** https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL/releases/tag/v3.0.0
3. **Wiki & Docs (13 languages):** https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL/wiki

If you manage to break the parser, spot a leak, or have sharp feedback on the semantics or C99 output, open an issue or drop it in the comments. That's the best way to make `v3.1` rock solid.

---

**Update (Dec 25 — Commit `86226c0`):** Based on great feedback in the comments below, `upl_core.wasm` now exports `wasm_check_and_emit_json()`, returning LSP-compatible structured diagnostics (`{line, col, endLine, endCol, severity, message}`) directly across the WebAssembly boundary (`85,674 bytes` / `83.7 KB` total, verified with zero leaks across 800-call stress tests). You can see it live on the **use-after-move (Error)** preset in the playground.

