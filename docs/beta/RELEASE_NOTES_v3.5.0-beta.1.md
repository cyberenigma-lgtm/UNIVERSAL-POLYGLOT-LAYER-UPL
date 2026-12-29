# UPL+ Beta — Release Notes (`v3.5.0-beta.1`)

> **Version clarity:** `v3.4.0` is the current stable public release (`compiler/` + `noxferion.upl-lang`). **`v3.5.0-beta.1`** is the new beta release adding the four direct emitters (`PE32+`, `ELF64`, `WASM`, flat `.bin`), the structured Pascal frontend (`pas2upl`), the 10-language canonical table, the OpenGL GPU games showcase, and the parallel IDE extension (`noxferion.upl-plus-beta`).

> **Honest scope:** Direct Zero-GCC backends (`PE32+`, `ELF64`, `WASM`, flat `.bin`) compile a focused systems subset (`i32`, `bool`, functions, recursion, `if`/`while`, console, Win32 GUI, CPU intrinsics). Larger projects using `struct`, `f64`, pointers `*T`, or C99 `embed { ... }` compile through `uplc_stage1` (emitting ANSI C99 via GCC).

---

## Highlights / Novedades
- **4 direct native targets from one AST** (zero GCC / zero LLVM / zero Emscripten / zero Python):
  - Windows x86_64 `PE32+` (`1,024–3,072 B`, 3-DLL IAT, `CPUID`/`RDTSC`/`XGETBV`)
  - Linux x86_64 `ELF64` (`161–604 B`, direct `syscall` `0F 05`, zero `libc` — verified live on Linux `6.6.87.2-WSL2 x86_64`)
  - WebAssembly `.wasm` (`40–259 B`, LEB128 — verified live on V8 / Node.js)
  - Bare-Metal flat x86_64 `.bin` (`31–158 B`, `0 B` header — verified live in raw executable memory)
- **10-language canonical core (`EN, ES, FR, PT, DE, RU, ZH, KO, JA, HI`, `conflicts=0`) + structured Pascal frontend (`pas2upl.exe`)** — bit-for-bit identical `.text` (`33/33`, `CRC32`: PE `0x4FC57970`, ELF `0xA8BE23FE`, WASM `0x70E86AC0`).
- **2 OpenGL GPU showcase games (`~72–75 KB` each, silent fallback when `assets/` is absent):**
  - `electronic_sensations_3d.exe` (`75,776 B`)
  - `starlight_vanguard.exe` (`72,192 B`)
  - Soundtrack license notice included (`games/LICENSE-MUSIC.txt`).
- **Parallel IDE extension:** `upl-plus-beta-3.5.0-beta.1.vsix` (`37,919 B`).
- **Release Wiki (5 pages):** included in `wiki/` (`Home`, `Direct-Backends`, `Languages-and-Pascal`, `Games-and-IDE`, `Verification-Scoreboard`).
- **Verification scoreboard:** **`980 / 980 (100.0 %, 0 compiler warnings)`**.

## Artifacts & SHA-256 (`SHA256SUMS.txt`)
```text
81880E8175261926EF2A9FAC843591B727AB4B3093AF6D1A98AF949B1741BE1B  UPL-Plus-Beta-Release-v1.0.zip
C7D3CE0929B6BD316252127A7B8D95AAB3DE5CD7311A9FA69490A633D9D06224  upl-plus-beta-3.5.0-beta.1.vsix
```

**Author:** Noxferion / Jose Manuel Moreno — *Built from zero in Spain.*

