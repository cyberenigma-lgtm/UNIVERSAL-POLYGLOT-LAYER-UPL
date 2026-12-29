# UPL+ Games Showcase

> **Language / Idioma:** English | [Español](README.md)

Two native Windows x86_64 **OpenGL GPU-accelerated** games written in **UPL+** (~72–75 KB each, **zero external engines**, **zero extra DLLs**).

---

## 1. Electronic Sensations 3D (`electronic_sensations_3d.exe`)
Anti-gravity 3D orbital track racer with 6 faceted craft, cyber tunnels, neon skyscrapers, jump ramps, 3D spark collisions, exterior/cockpit cameras, and *Beat Sync Boost*.

| Key | Action |
|---|---|
| Mouse / `←` `→` + `ENTER` | Pick ship on the live 3D grid and launch |
| `W/A/S/D` or Arrows | Thrust, steer, airbrake |
| `SPACE` | *Beat Sync Boost* on the pulse |
| `C` or `V` | Toggle exterior (`EXT`) / cockpit (`CABINA`) view |
| `M` | Next audio track in `assets/` |
| `R` | Restart race |
| `ESC` | Quit |

---

## 2. Starlight Vanguard v2.0 (`starlight_vanguard.exe`)
Horizontal sci-fi shoot-'em-up featuring **3 distinct stages** with unique palettes, ringed planets/asteroids, OST tracks, and multi-phase bosses (`IRON CITADEL`, `CRIMSON VALKYRIE`, `HYPERION CORE`), detachable *Force Pod*, and charged *Wave Beam*.

| Key | Action |
|---|---|
| `W/A/S/D` or Arrows | Move ship |
| `SPACE` (tap) | Rapid plasma fire (triple shot with `TRI` pickup) |
| `SPACE` (hold & release) | Penetrating charged `WAVE BEAM` |
| `Q` or `SHIFT` | Toggle *Force Pod* front / rear |
| `M` | Next audio track in `assets/` |
| `R` | Restart game |
| `ESC` | Quit |

---

## Build from source
```powershell
.\build_games.ps1 -UplcPath "path\to\uplc_stage1.exe"
```

## Requirements
- Windows 10 / 11 x86_64
- Basic OpenGL support (`opengl32.dll`, built into Windows)
- Optional audio: place `.wav` tracks in the relative `assets/` subfolder next to the `.exe`. If `assets/` is empty or removed, **both games run cleanly in silent fallback mode with zero crashes**.

## Credits & Copyright (OST)
- Code & compiler: **Noxferion / Jose Manuel Moreno** (*Built from zero in Spain*).
- Original soundtrack: ***Electronic Sensations*** — registered work by **Noxferion / Jose Manuel Moreno**. Master audio files are not redistributed inside this source folder; playback is supported when the user supplies them in `assets/`.
- Local high scores (`scores.dat`, `sv_scores.dat`): signed via `std_ext/hash_pure.upl` (IEEE CRC32, `0% embed`).

