# UPL+ v2.4.0 — Deterministic Systems Language & C99 Compiler

**English** | [Español](README.es.md)

**UPL+** is a compiled, strongly typed systems programming language built on a standalone **ANSI C99 compiler** with zero garbage collection, deterministic LIFO resource cleanup, and built-in static auditing.

## Core Features
- **Zero-GC Deterministic Memory:** Linear ownership (own/move) paired with scope-bound defer cleanup.
- **Built-in Static Auditor (uplc audit):** Verifies resource lifetimes, lock hierarchies, and shared immutability at compile time.
- **C99 & WebAssembly Targets:** Compiles to native 64-bit executables via GCC/Clang or standalone .wasm modules (--target wasm32).
- **Exact Decimal Math (comp3):** Packed BCD decimal types without floating-point rounding drift.
- **Bilingual Lexer:** Native English and Spanish keywords at the token level.

## Quickstart
`ash
./upl.sh --version
./bin/uplc audit examples/quickstart_30s.upl
./bin/uplc run examples/quickstart_30s.upl
`

## License
Open Core compiler and standard library licensed under **Apache 2.0**. Commercial engines are distributed separately (see NOTICE.md).
