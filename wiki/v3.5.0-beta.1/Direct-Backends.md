# Direct Backends (One Shared AST → Four Targets)

[← Home](Home.md)

All four emitters consume the exact same AST produced by `upl_parser.upl` with **zero GCC, zero LLVM, zero Emscripten, and zero Python**.

| Target | Compiler | Output Format | ABI / Syscall | Measured Size | Verified Live |
|---|---|---|---|---|---|
| Windows x86_64 | `upl_x64_direct.exe` | `PE32+` (3-DLL IAT: `KERNEL32`, `USER32`, `GDI32`) | Win64 ABI | `1,024–3,072 B` | Windows x86_64 silicon |
| Linux x86_64 | `upl_elf64_direct.exe` | `ELF64` (`64B` ehdr + `56B` `PT_LOAD`, zero `libc`) | SysV + `syscall` (`0F 05`) | `161–604 B` | Linux `6.6.87.2-WSL2 x86_64` |
| WebAssembly | `upl_wasm_direct.exe` | `.wasm` (LEB128 bytecode) | Stack VM (optional `env.print_*`) | `40–259 B` | V8 / Node.js |
| Bare-Metal | `upl_bin_direct.exe` | Flat x86_64 `.bin` (`0 B` header) | RIP-relative (`jmp main` at byte 0) | `31–158 B` | Raw `VirtualAlloc` execution |

## Usage / Uso
```powershell
# Windows PE32+ (Zero-GCC)
upl_x64_direct.exe input.upl output.exe

# Linux ELF64 (direct syscall 0F 05)
upl_elf64_direct.exe input.upl output.elf

# WebAssembly (.wasm)
upl_wasm_direct.exe input.upl output.wasm

# Bare-Metal flat x86_64 (.bin)
upl_bin_direct.exe input.upl output.bin
```

## Live Linux 6.6.87.2 Output / Salida real en Linux
```text
[RUN] ret42.elf                (161B) exit=42  out=''
[RUN] hello_elf.elf            (213B) exit=0   out='UPL+ ELF64 syscall (0F 05)!'
[RUN] fact_from_pascal.elf     (444B) exit=120 out='Pascal Fact(5) = 120'
[RUN] fib_sum_from_pascal.elf  (595B) exit=55  out='Pascal sum(1..10) = 55'
[RUN] gcd_from_pascal.elf      (604B) exit=27  out='GCD(48,18)=6 GCD(1071,462)=21'
```

## Silicon Intrinsics (PE32+ & Bare-Metal)
- `cpuid_eax(leaf, sub)`, `cpuid_ebx`, `cpuid_ecx`, `cpuid_edx` (`0F A2`)
- `rdtsc_lo()`, `rdtsc_hi()` (`0F 31`)
- `xgetbv_lo(idx)` (`0F 01 D0`)

