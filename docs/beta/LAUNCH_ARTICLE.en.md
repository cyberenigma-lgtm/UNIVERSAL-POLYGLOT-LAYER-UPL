# One AST, Four Native Targets (31 B to 75 KB), Ten Human Languages: Introducing UPL+ Beta

> **Honest scope upfront:** UPL+ has two modes. The **direct Zero-GCC backends** (`PE32+`, `ELF64`, `WASM`, flat `.bin`) compile a focused systems subset (`i32`, `bool`, functions, recursion, `if`/`while`, console, Win32 GUI, and CPU intrinsics) with zero external compiler. Larger projects using `struct`, `f64`, pointers `*T`, or C99 `embed { ... }` blocks compile through the self-hosted `uplc_stage1` frontend emitting ANSI C99 via GCC. Everything below is measured and reproducible.

**Links:** [GitHub Repository](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL) · [Release `v1.0-beta` (`UPL-Plus-Beta-Release-v1.0.zip`)](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL/releases)  
**Tags:** `#compilers` `#webassembly` `#showdev` `#systems`

---

## Why build UPL+ instead of another language that looks like Rust or Python?

Three practical problems drive the design:

1. **Tiny, instant, dependency-free executables.** Copy one small compiler and emit standalone binaries you can send over email or keep on a USB drive — no 10 GB SDKs, no heavy runtimes, no package managers.
2. **Native programming in your own human language.** Ten core languages (`EN, ES, FR, PT, DE, RU, ZH, KO, JA, HI`) map cleanly (`conflicts = 0`) to the exact same AST. Code written in Spanish, Japanese, Hindi, or English compiles to the **exact same machine-code bytes**.
3. **A codebase small enough to read in an afternoon.** You can trace a program from lexer to AST to raw `PE32+` / `ELF64` / `WASM` / bare-metal opcodes without fighting millions of lines of compiler infrastructure.

---

## Measured results (zero external compiler on direct targets)

All four targets come from **one shared AST** (`upl_parser.upl`):

| Target | Format | Measured size | Verified live on |
|---|---|---|---|
| Windows x86_64 | `PE32+` (`.exe`, 3-DLL IAT) | `1,024–3,072 B` | Windows x86_64 silicon (`361/361` zero-tolerance suite) |
| Linux x86_64 | `ELF64` (direct `syscall` `0F 05`, zero `libc`) | `161–604 B` | `Linux 6.6.87.2-microsoft-standard-WSL2 x86_64` (`5/5`) |
| WebAssembly | `.wasm` (LEB128, zero Emscripten) | `40–259 B` | V8 / Node.js `WebAssembly.instantiate` (`5/5`) |
| Bare-Metal | Flat x86_64 `.bin` (`0 B` header) | `31–158 B` | Raw executable memory with `RDTSC` (`4/4`) |

Sample outputs executed verbatim on Linux 6.6:

```text
[RUN] ret42.elf                (161B) exit=42  out=''
[RUN] hello_elf.elf            (213B) exit=0   out='UPL+ ELF64 syscall (0F 05)!'
[RUN] fact_from_pascal.elf     (444B) exit=120 out='Pascal Fact(5) = 120'
[RUN] fib_sum_from_pascal.elf  (595B) exit=55  out='Pascal sum(1..10) = 55'
[RUN] gcd_from_pascal.elf      (604B) exit=27  out='GCD(48,18)=6 GCD(1071,462)=21'
```

And the exact same **10 human languages + absorbed Pascal** (`pas2upl.exe`) produce **identical `.text` bytes**:

```text
[ISO] PE32+ .text CRC32=0x4FC57970 | ELF64 .text CRC32=0xA8BE23FE | WASM CRC32=0x70E86AC0
[PASS] Z2: Bit-for-bit isomorphism 10 languages + Pascal (PE/ELF/WASM) -> 33/33 (100.000%)
```

---

## Proof that it runs real software: two OpenGL GPU games (~75 KB each)

Both ship inside the release pack (zero Unity, zero Unreal, zero extra DLLs; dynamic `opengl32.dll` + `winmm.dll`, with silent fallback if optional `assets/` audio is absent):

- **Electronic Sensations 3D (`75,776 B`)** — 3D elevated orbital track racer with 6 faceted craft, cyber tunnels, neon skyscrapers, jump ramps, 3D spark collisions, exterior/cockpit cameras, and *Beat Sync Boost*.
- **Starlight Vanguard v2.0 (`72,192 B`)** — 3-stage horizontal sci-fi shoot-'em-up with ringed planets, asteroids, circular shield, detachable *Force Pod*, charged *Wave Beam*, and 3 multi-phase bosses.

![Electronic Sensations 3D running on OpenGL GPU](../../games/screenshots/electronic_sensations_3d.png)
![Starlight Vanguard v2.0 running on OpenGL GPU](../../games/screenshots/starlight_vanguard.png)

Original soundtrack: ***Electronic Sensations*** by Noxferion (Jose Manuel Moreno).

---

## What is NOT done yet (roadmap after this release)

- Unifying `struct`, `f64`, pointers `*T`, and arrays into the direct Zero-GCC backend so GCC is no longer needed even for large projects.
- Growing `std_ext/` minimally (clean input, basic networking, small 2D/3D helpers) without bloating the language.
- Expanding `pas2upl` beyond its current structured Pascal subset.

---

## Verification scoreboard (`980 / 980`, `0` compiler warnings)

- Sovereign 0-Python 8-phase suite: `207/207`
- Sovereign 0-Python Pascal + 10-language ELF64 suite: `61/61`
- Sovereign 0-Python zero-tolerance suite (`PUSHFQ` flags, `0xDEADBEEFCAFEBABE` register/stack poisoning across `21,891` recursive calls, `1,000,000`-iter `RDTSC` silicon audit): `361/361`
- Private self-host, path tracer & runtime stress suites: `92/92` + `100/100` + `35/35` + `100/100` + `8/8`
- Live target execution: Linux `5/5`, WASM V8 `5/5`, Bare-Metal `4/4`, OpenGL GPU games clean-room `2/2`

**Links:** [GitHub Repository](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL) · [Release `v1.0-beta` (`UPL-Plus-Beta-Release-v1.0.zip`)](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL/releases)  
**Author:** Noxferion / Jose Manuel Moreno — *Built from zero in Spain.*

