# Verification Scoreboard (`980 / 980`, `0` warnings)

[← Home](Home.md)

Every check below was compiled and executed with **zero warnings**:

| Suite | Scope | Result |
|---|---|---|
| `verify_all_private.ps1` | Self-host + path tracer + runtime integration | **`92 / 92`** |
| `stress_stage1_stage2_100.ps1` | Stage 1 + Stage 2 stress (`675K+` cycles) | **`100 / 100`** |
| `verify_stage3.ps1` | 10 languages + bit-for-bit C99 SHA-256 | **`35 / 35`** |
| `stress_x64_direct_100.py` | Direct Zero-GCC PE32+ stress | **`100 / 100`** |
| `test_hash_pure.upl` | IEEE CRC32 + FNV-1a (`0% embed`) | **`8 / 8`** |
| `run_8_test_phases.upl` | 8-phase sovereign suite (**0 Python**) | **`207 / 207`** |
| `verify_pascal_elf64.upl` | Pascal + 10 langs + ELF64 (**0 Python**) | **`61 / 61`** |
| `verify_zero_tolerance.upl` | `PUSHFQ` flags + `0xDEADBEEFCAFEBABE` poisoning (`21,891` calls) + `RDTSC` `1M` (**0 Python**) | **`361 / 361`** |
| Linux `6.6.87.2-WSL2 x86_64` | Live `.elf` execution (`161–604 B`, `0F 05`) | **`5 / 5`** |
| V8 / Node.js | Live `.wasm` execution (`40–259 B`) | **`5 / 5`** |
| Bare-Metal `.bin` | Live raw execution (`31–158 B`, `0 B` header) | **`4 / 4`** |
| Stage 4 GPU Games | Clean-room build + silent fallback (`[CLEAN]`) | **`2 / 2`** |
| **Total** | | **`980 / 980 (100.0%)`** |

## Key Bugs Caught & Fixed by These Suites
- `upl_emitter.upl`: non-EN `true` literals (incl. PT `verdadeiro`) fixed → bit-for-bit C99 match `35/35`.
- `pas2upl.upl`: infinite loop on malformed `if then else` fixed with forward-progress guards → fuzz `20/20`.
- `upl_x64_direct.upl`: `strtol` 32-bit LLP64 clamp on `-2147483648` fixed with `strtoll` → `312/312`.
- `verify_zero_tolerance.upl`: register-allocation-proof RIP-relative trampoline for `0xDEADBEEFCAFEBABE` poisoning → `5/5`.

