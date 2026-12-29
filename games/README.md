# UPL+ Games Showcase

> **Idioma / Language:** Español | [English](README.en.md)

Dos juegos nativos de Windows x86_64 acelerados por **OpenGL GPU** escritos en **UPL+** (~72–75 KB cada ejecutable, **cero motores externos**, **cero DLLs extra**).

---

## 1. Electronic Sensations 3D (`electronic_sensations_3d.exe`)
Juego de carreras antigravedad en circuito orbital 3D con 6 naves, túneles cibernéticos, rascacielos de neón, saltos, colisiones con chispas 3D, cámara exterior/cabina y *Beat Sync Boost*.

| Tecla | Acción |
|---|---|
| Ratón / `←` `→` + `ENTER` | Elegir nave en la parrilla 3D y salir a pista |
| `W/A/S/D` o Flechas | Acelerar, girar, frenar |
| `ESPACIO` | *Beat Sync Boost* al golpe del pulso |
| `C` o `V` | Alternar vista exterior (`EXT`) / cabina (`CABINA`) |
| `M` | Cambiar pista de audio en `assets/` |
| `R` | Reiniciar carrera |
| `ESC` | Salir |

---

## 2. Starlight Vanguard v2.0 (`starlight_vanguard.exe`)
Shoot-'em-up espacial horizontal de **3 fases distintas**, cada una con su paleta, planeta/asteroides, música y jefe propio (`IRON CITADEL`, `CRIMSON VALKYRIE`, `HYPERION CORE`), módulo *Force Pod* acoplable y rayo cargado *Wave Beam*.

| Tecla | Acción |
|---|---|
| `W/A/S/D` o Flechas | Mover la nave |
| `ESPACIO` (toque) | Disparo rápido láser (triple con mejora `TRI`) |
| `ESPACIO` (mantener y soltar) | Rayo cargado penetrante (`WAVE BEAM`) |
| `Q` o `SHIFT` | Cambiar *Force Pod* delante / detrás |
| `M` | Cambiar pista de audio en `assets/` |
| `R` | Reiniciar partida |
| `ESC` | Salir |

---

## Compilar desde fuente
```powershell
.\build_games.ps1 -UplcPath "ruta\a\uplc_stage1.exe"
```

## Requisitos
- Windows 10 / 11 x86_64
- Soporte básico OpenGL (`opengl32.dll`, incluido en Windows)
- Audio opcional: coloca tus archivos `.wav` en la subcarpeta `assets/` junto al `.exe`. Si `assets/` está vacía o no existe, **ambos juegos arrancan y funcionan sin errores en modo silencioso**.

## Créditos y derechos de autor (OST)
- Código y compilador: **Noxferion / Jose Manuel Moreno** (*Built from zero in Spain*).
- Banda sonora original: ***Electronic Sensations*** — obra registrada de **Noxferion / Jose Manuel Moreno**. Los archivos de audio originales no se redistribuyen en este repositorio de código fuente; su uso se autoriza únicamente para reproducción dentro del juego cuando el usuario los añade en `assets/`.
- Récords locales (`scores.dat`, `sv_scores.dat`): firmados con `std_ext/hash_pure.upl` (IEEE CRC32, `0 % embed`).

