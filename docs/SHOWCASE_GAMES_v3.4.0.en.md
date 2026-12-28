# UPL+ v3.4.0 — Games & Raw GPU Showcase (Zero Dependencies)

> **Versión en español:** [SHOWCASE_GAMES_v3.4.0.md](SHOWCASE_GAMES_v3.4.0.md)

Every demo in this gallery is written in **UPL+**, transpiled to **native C99**, and compiled into standalone Windows x64 binaries with **no SDL, no GLFW, no GLEW/GLAD, no Vulkan SDK, and zero external assets or textures on disk**.

All frame rates below were measured live on the host machine with **`Intel(R) Graphics`** (`vendorID=0x8086`, `deviceID=0x7dd5`, Vulkan `1.4.359`, 16 hybrid cores / 22 logical threads).

---

## Binary Size & Live Performance Summary

| Demo / Game | UPL+ Source | Binary Size | Backend | Live FPS |
| :--- | :--- | ---: | :--- | ---: |
| **UPL+ 3ds Max Studio Pro (Quad View)** | `examples/upl_3dsmax_studio.upl` | `65,536 B` (`64.0 KB`) | Win32 UI + OpenGL 3.3 Core | **`833.3 FPS`** |
| **UPL+ 3D Studio (Mirror `1920×1080`)** | `examples/upl_blender3d_studio.upl` | `58,880 B` (`57.5 KB`) | OpenGL 3.3 Core / GLSL 330 | **`390.0 FPS`** |
| **Neon Drift v6 Speed (NFS-style)** | `examples/upl_nfs_racing_gl.upl` | `74,240 B` (`72.5 KB`) | OpenGL 3.3 Core / GLSL 330 | **`275.8 FPS`** |
| **Aetheria MMO v6 (WoW Ogre + Lake)** | `examples/upl_mmo_demo_gl.upl` | `79,360 B` (`77.5 KB`) | OpenGL 3.3 Core / GLSL 330 | `52.1 FPS` |
| **Aetheria MMO (Open World + 1st Person)** | `examples/upl_mmo_demo_gl.upl` | `76,288 B` (`74.5 KB`) | OpenGL 3.3 Core / GLSL 330 | `73.7–78.8 FPS` |
| **Doom 3D GPU GLSL** | `examples/doom_3d_gpu_glsl.upl` | `55,808 B` (`54.5 KB`) | OpenGL 3.3 Core / GLSL 330 | **`1,830.0 FPS`** |
| **OpenGL 3.3 Multi-Scene (4 PBR scenes)** | `examples/upl_gpu_multiscene.upl` | `58,368 B` (`57.0 KB`) | OpenGL 3.3 Core / GLSL 330 | **`494.0 FPS`** |
| **OpenGL 3.3 PBR Raymarcher** | `examples/upl_gpu_opengl3d.upl` | `55,808 B` (`54.5 KB`) | OpenGL 3.3 Core / GLSL 330 | **`296.0 FPS`** |
| **Vulkan 1.4 Baremetal (0 SDK / 0 Headers)** | `examples/upl_vulkan_baremetal.upl` | `52,736 B` (`51.5 KB`) | Vulkan 1.4 (`vulkan-1.dll`) | `60.0 FPS` (sync) |
| **Doom 3D HD (32×32, enemies, HUD)** | `examples/doom_3d_textured_win.upl` | `67,072 B` (`65.5 KB`) | Win32 GDI CPU (`640×400`) | `32.0 FPS` |
| **Wolfenstein 3D Ultra (marble reflections)** | `examples/wolfenstein_3d_ultra_win.upl` | `61,952 B` (`60.5 KB`) | Win32 GDI CPU (`960×540`) | Native CPU |
| **R-Type Arcade (3 bosses, Wave Cannon)** | `examples/rtype_arcade_win.upl` | `59,904 B` (`58.5 KB`) | Win32 GDI CPU | Native CPU |
| **Pang! Arcade (4 levels)** | `examples/pang_arcade_win.upl` | `54,784 B` (`53.5 KB`) | Win32 GDI CPU | Native CPU |
| **Doom 3D ASCII Raycaster** | `examples/doom_3d_engine.upl` | `311,529 B` (`304 KB`) | Win32 Console | `30.0 FPS` |

---

## Live Screenshots

### 0A. UPL+ 3ds Max Studio Pro (`833.3 FPS` · `64.0 KB`) & UPL+ 3D Studio (`390.0 FPS` · `57.5 KB`)
*3D editor featuring 4 synchronized viewports (`TOP | FRONT | LEFT | PERSPECTIVE`), clickable native Win32 command panel, 3D RGB transform gizmo, 8 PBR materials, wireframe overlay `[F3]`, smooth organic `smin` blend `[B]`, and scene export `[P]`.*

![UPL+ 3ds Max Studio Pro Quad Viewport](release_v3.4.0/screenshots/15_upl_3dsmax_studio_quad.jpg)
![UPL+ 3D Studio Mirror Fullscreen](release_v3.4.0/screenshots/14_upl_3d_studio_mirror.jpg)

### 0B. Neon Drift v6 Speed — Need for Speed Style (`275.8 FPS` · `72.5 KB`)
*SDF fastback supercar with metallic candy clearcoat and carbon-fiber GT wing, wet asphalt with tire tracks and puddles, radial speed lines, dual NOS flames, streetlamp poles every `14 m`, in-shader GLSL `7-segment` speedometer, and chase/hood cameras (`V`).*

![Neon Drift v6 NOS 316 km/h](release_v3.4.0/screenshots/13_neon_drift_nos_316kmh.jpg)
![Neon Drift v6 Hood Cam 295 km/h](release_v3.4.0/screenshots/12_neon_drift_hood_310kmh.jpg)

### 1. Aetheria MMO v6 — Sculpted WoW-Style Ogre + Real-Time Lake Reflections
*Anatomical SDF neck & skull, furrowed brow, deep-set eye sockets, broad nose, underbite jaw, 4 tusks, pointed ears with gold earring, tribal mohawk, battle scar, and war-paint. Real-time raymarched water reflects the ogre, obelisk, 4 carved pillars, and distant cyan portal arch with zero banding.*

![Aetheria MMO v6 Ogre](release_v3.4.0/screenshots/11_aetheria_mmo_v6_ogre.jpg)

### 2. Aetheria MMO — Expanded Open World & 1st-Person FreeCam (`V`)
*Procedural pine forest, ancient stone portal arch, rolling hills, snow-capped mountains, and reflective lake.*

![Aetheria MMO Open World](release_v3.4.0/screenshots/09_aetheria_mmo_world.jpg)
![Aetheria MMO First Person](release_v3.4.0/screenshots/10_aetheria_mmo_firstperson.jpg)

### 3. Doom 3D GPU GLSL (`1,830.0 FPS` · `54.5 KB`)
*GPU-raycasted 3D corridor with floor reflections in pure GLSL over OpenGL 3.3 Core at `1264×681`.*

![Doom 3D GPU GLSL](release_v3.4.0/screenshots/08_doom_3d_gpu_glsl.jpg)

### 4. OpenGL 3.3 Core — PBR Raymarcher (`296.0 FPS`) & Multi-Scene (`494.0 FPS`)
*Golden PBR torus, reflective spheres, black hole, cyberpunk city, and crystal scenes selectable via `1/2/3/4`.*

![OpenGL 3.3 PBR Raymarcher](release_v3.4.0/screenshots/05_opengl33_pbr_raymarcher.jpg)
![OpenGL 3.3 Multi-Scene](release_v3.4.0/screenshots/07_opengl33_multiscene.jpg)

### 5. Vulkan 1.4 Baremetal (`51.5 KB` · `0 SDK / 0 Headers`)
*Direct dynamic loading of `vulkan-1.dll` with a live swapchain on `Intel(R) Graphics` (`1008×601`, `60.0 FPS`).*

![Vulkan 1.4 Baremetal](release_v3.4.0/screenshots/06_vulkan14_baremetal.png)

### 6. Classic Retro Games in Win32 CPU (R-Type & Doom 3D)
*From ASCII console raycasting to a `640×400` textured 3D engine with a `32×32` map, minimap, enemies, and HUD, plus R-Type Arcade.*

![R-Type Arcade](release_v3.4.0/screenshots/04_rtype_arcade.png)
![Doom 3D HD CPU](release_v3.4.0/screenshots/03_doom_3d_hd_cpu.jpg)
![Doom 3D Textured](release_v3.4.0/screenshots/02_doom_3d_textured.jpg)
![Doom 3D ASCII](release_v3.4.0/screenshots/01_doom_3d_ascii.png)

---

## How to Build Any Demo

```powershell
# Example: Aetheria MMO v6 (OpenGL 3.3 Core)
.\bin\uplc.exe build examples\upl_mmo_demo_gl.upl -o examples\upl_mmo_demo_gl.upl.c --emit-c
gcc -std=c99 -O2 -s -Icompiler/runtime examples\upl_mmo_demo_gl.upl.c -o examples\upl_mmo_v6_ogre_face.exe -lopengl32 -lgdi32 -luser32 -lm -mwindows

# Example: Vulkan 1.4 Baremetal (0 SDK)
.\bin\uplc.exe build examples\upl_vulkan_baremetal.upl -o examples\upl_vulkan_baremetal.upl.c --emit-c
gcc -std=c99 -O2 -s -Icompiler/runtime examples\upl_vulkan_baremetal.upl.c -o examples\upl_vulkan_baremetal.exe -lgdi32 -luser32 -lm -mwindows
```

*(Note: **UPL+ v3.4.0** is held locally for verification and has **not** been published to GitHub yet until explicit confirmation.)*

