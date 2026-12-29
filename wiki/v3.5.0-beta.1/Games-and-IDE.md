# OpenGL GPU Games & IDE Extension

[← Home](Home.md)

## Two Native OpenGL GPU Showcase Games (~72–75 KB each)
Built with **zero Unity, zero Unreal, zero extra DLLs** (`opengl32.dll` + `winmm.dll` loaded dynamically, graceful silent fallback if optional `assets/` folder is absent):

### 1. Electronic Sensations 3D (`games/electronic_sensations_3d.exe` — `75,776 B`)
- 3D elevated orbital magnetic track with glowing triple plasma channels, cyber tunnels, neon skyscrapers, jump ramps (`AIR TIME!`), 6 faceted craft, 3D spark collisions, exterior/cockpit camera (`C`/`V`), 3D rotating ship selector, and *Beat Sync Boost* (`SPACE`).
- Local Top-10 leaderboard (`scores.dat`) signed with `std_ext/hash_pure.upl` (IEEE CRC32, `0% embed`).

### 2. Starlight Vanguard v2.0 (`games/starlight_vanguard.exe` — `72,192 B`)
- 3-stage horizontal sci-fi shoot-'em-up (`STARLIGHT HORIZON`, `VELVET NEBULA`, `BEYOND THE GRAVITY`), each with distinct planet/palette and boss (`IRON CITADEL`, `CRIMSON VALKYRIE`, `HYPERION CORE`).
- Circular energy shield, rotating detachable *Force Pod* (`Q`/`SHIFT`), charged penetrating *Wave Beam* (hold `SPACE`), and local Top-5 leaderboard (`sv_scores.dat`).

### Soundtrack License (`games/LICENSE-MUSIC.txt`)
Original soundtrack ***Electronic Sensations*** is a registered work by **Noxferion (Jose Manuel Moreno)**. Master audio files are not redistributed in the source repo; playback inside the games is permitted when supplied in `games/assets/`.

---

## Antigravity / VS Code Beta Extension (`upl-plus-beta-3.5.0-beta.1.vsix`)
Install side-by-side next to `noxferion.upl-lang` `3.4.0` via **Extensions → `...` → Install from VSIX...**

Commands (`Ctrl+Shift+P` → `UPL+ Beta`):
- Compile & Run Zero-GCC (`PE32+ 1–3 KB`)
- Emit Linux `ELF64` (`0F 05` syscall)
- Emit WebAssembly (`.wasm`)
- Emit Bare-Metal (`.bin`)
- Translate Pascal (`.pas`) → UPL+
- Build with Self-Host (`uplc_stage1.exe`)
- Run Sovereign Zero-Tolerance Suite (`0` Python)

