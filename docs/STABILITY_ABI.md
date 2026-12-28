# UPL+ Stability & ABI Compatibility Policy

This document states the versioning guarantees engineers can rely on before adopting **UPL+**.

## 1. Semantic Versioning (`MAJOR.MINOR.PATCH`)
- **PATCH (`3.4.x`):** bug fixes, warning cleanups, docs, and security fixes. Zero breaking changes.
- **MINOR (`3.x.0`):** new stdlib modules, lexer aliases, tests, and additive C ABI functions. Existing `.upl` source and `UPL_RT_ABI_VERSION` remain compatible.
- **MAJOR (`4.0.0`):** reserved for breaking syntax, stdlib signature, or C ABI changes.

## 2. Runtime C ABI Guarantee (`compiler/runtime/upl_rt.h`)
- Current ABI: **`UPL_RT_ABI_VERSION = 1`**.
- External callers (`C`, `C++`, `Rust`, `Python ctypes`, `Ruby Fiddle`, `NeuroCOBOL` plugins) should assert:
  ```c
  if (upl_rt_abi_version() != UPL_RT_ABI_VERSION) { /* refuse incompatible DLL */ }
  ```
- Existing exported functions (`upl_rt_arena_*`, `upl_rt_secure_zero`, `upl_rt_key_split3`, `upl_rt_key_join3_verified`) keep stable signatures and return semantics across all `ABI=1` releases.

## 3. CLI & Test Exit-Code Guarantee
- Starting with **`v3.4.0`**, `uplc run <file.upl>` **always propagates the real exit code** of the compiled binary on Windows and POSIX (`WIFEXITED`/`WEXITSTATUS`), making CI gating trustworthy.

## 4. Known Boundaries (Honest Scope)
- **Static AST aliases vs. dynamic interpreters:** lexer aliases (`def`, `func`, `function`, `local`, `switch`, etc.) compile directly to the same C99 AST with zero runtime overhead. Dynamic full runtimes (e.g., Python `pip` libraries, Ruby gems) or proprietary engines (e.g., `NeuroCOBOL`) integrate through the external `UplPluginDescriptor` C ABI.
- **3-way triad (`t2 / t6 / t8`):** tamper-detection / obfuscation helper (`fail-closed`). For sensitive data at rest, pair with standard authenticated encryption (`AES-256-GCM` or `ChaCha20-Poly1305`).
- **Pre-release status:** `v3.3.0` is the latest published GitHub Release; `v3.4.0` is finalized and verified locally (`23/23 PASS`) pending final LSP binary swap and push.

