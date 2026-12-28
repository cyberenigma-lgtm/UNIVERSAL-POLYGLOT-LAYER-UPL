# UPL+ v3.4.0 — Galería de Juegos y Demos GPU (Cero Dependencias)

> **English version:** [SHOWCASE_GAMES_v3.4.0.en.md](SHOWCASE_GAMES_v3.4.0.en.md)

Todas las demostraciones de esta galería están escritas en **UPL+**, transpiladas a **C99 nativo** y compiladas en binarios independientes para Windows x64 **sin SDL, sin GLFW, sin GLEW/GLAD, sin SDK de Vulkan y sin assets ni texturas externas en disco**.

Todas las mediciones reales se tomaron en el equipo anfitrión con **`Intel(R) Graphics`** (`vendorID=0x8086`, `deviceID=0x7dd5`, Vulkan `1.4.359`, 16 núcleos híbridos / 22 hilos lógicos).

---

## Resumen de binarios y rendimiento real

| Demo / Juego | Archivo fuente UPL+ | Binario | Backend | FPS reales |
| :--- | :--- | ---: | :--- | ---: |
| **UPL+ 3ds Max Studio Pro (4 visores)** | `examples/upl_3dsmax_studio.upl` | `65,536 B` (`64.0 KB`) | Win32 UI + OpenGL 3.3 Core | **`833.3 FPS`** |
| **UPL+ 3D Studio (Mirror `1920×1080`)** | `examples/upl_blender3d_studio.upl` | `58,880 B` (`57.5 KB`) | OpenGL 3.3 Core / GLSL 330 | **`390.0 FPS`** |
| **Neon Drift v6 Speed (estilo NFS)** | `examples/upl_nfs_racing_gl.upl` | `74,240 B` (`72.5 KB`) | OpenGL 3.3 Core / GLSL 330 | **`275.8 FPS`** |
| **Aetheria MMO v6 (Ogro WoW + Lago)** | `examples/upl_mmo_demo_gl.upl` | `79,360 B` (`77.5 KB`) | OpenGL 3.3 Core / GLSL 330 | `52.1 FPS` |
| **Aetheria MMO (Mundo + 1.ª Persona)** | `examples/upl_mmo_demo_gl.upl` | `76,288 B` (`74.5 KB`) | OpenGL 3.3 Core / GLSL 330 | `73.7–78.8 FPS` |
| **Doom 3D GPU GLSL** | `examples/doom_3d_gpu_glsl.upl` | `55,808 B` (`54.5 KB`) | OpenGL 3.3 Core / GLSL 330 | **`1,830.0 FPS`** |
| **OpenGL 3.3 Multi-Scene (4 escenas PBR)** | `examples/upl_gpu_multiscene.upl` | `58,368 B` (`57.0 KB`) | OpenGL 3.3 Core / GLSL 330 | **`494.0 FPS`** |
| **OpenGL 3.3 PBR Raymarcher** | `examples/upl_gpu_opengl3d.upl` | `55,808 B` (`54.5 KB`) | OpenGL 3.3 Core / GLSL 330 | **`296.0 FPS`** |
| **Vulkan 1.4 Baremetal (0 SDK / 0 Headers)** | `examples/upl_vulkan_baremetal.upl` | `52,736 B` (`51.5 KB`) | Vulkan 1.4 (`vulkan-1.dll`) | `60.0 FPS` (sync) |
| **Doom 3D HD (32×32, enemigos, HUD)** | `examples/doom_3d_textured_win.upl` | `67,072 B` (`65.5 KB`) | Win32 GDI CPU (`640×400`) | `32.0 FPS` |
| **Wolfenstein 3D Ultra (con reflejos)** | `examples/wolfenstein_3d_ultra_win.upl` | `61,952 B` (`60.5 KB`) | Win32 GDI CPU (`960×540`) | CPU nativo |
| **R-Type Arcade (3 bosses, Wave Cannon)** | `examples/rtype_arcade_win.upl` | `59,904 B` (`58.5 KB`) | Win32 GDI CPU | CPU nativo |
| **Pang! Arcade (4 niveles)** | `examples/pang_arcade_win.upl` | `54,784 B` (`53.5 KB`) | Win32 GDI CPU | CPU nativo |
| **Doom 3D ASCII Raycaster** | `examples/doom_3d_engine.upl` | `311,529 B` (`304 KB`) | Consola Win32 | `30.0 FPS` |

---

## Capturas reales en pantalla

### 0A. UPL+ 3ds Max Studio Pro (`833.3 FPS` · `64.0 KB`) & UPL+ 3D Studio (`390.0 FPS` · `57.5 KB`)
*Editor 3D con 4 visores sincronizados (`TOP | FRONT | LEFT | PERSPECTIVE`), panel lateral nativo clicable, gizmo 3D RGB, 8 materiales PBR, modo wireframe `[F3]`, fusión orgánica `smin` `[B]` y exportación de escenas `[P]`.*

![UPL+ 3ds Max Studio Pro Quad Viewport](release_v3.4.0/screenshots/15_upl_3dsmax_studio_quad.jpg)
![UPL+ 3D Studio Mirror Fullscreen](release_v3.4.0/screenshots/14_upl_3d_studio_mirror.jpg)

### 0B. Neon Drift v6 Speed — Estilo Need for Speed (`275.8 FPS` · `72.5 KB`)
*Superdeportivo fastback en SDF con pintura candy metalizada y alerón de carbono, asfalto mojado con huellas de neumáticos y charcos, líneas de velocidad radiales, doble llama de NOS, farolas cada `14 m`, velocímetro digital `7-segmentos` en GLSL y cámara trasera/capó (`V`).*

![Neon Drift v6 NOS 316 km/h](release_v3.4.0/screenshots/13_neon_drift_nos_316kmh.jpg)
![Neon Drift v6 Hood Cam 295 km/h](release_v3.4.0/screenshots/12_neon_drift_hood_310kmh.jpg)

### 1. Aetheria MMO v6 — Ogro esculpido estilo WoW + reflejos reales en el lago
*Cuello y cráneo anatómicos en SDF, ceño fruncido, cuencas oculares profundas, nariz ancha, mandíbula, 4 colmillos, orejas puntiagudas con aro dorado, cresta tribal, cicatriz y pintura de guerra. El lago refleja al ogro, el obelisco, los 4 pilares y el portal cian sin bandas negras.*

![Aetheria MMO v6 Ogro](release_v3.4.0/screenshots/11_aetheria_mmo_v6_ogre.jpg)

### 2. Aetheria MMO — Mundo abierto ampliado y cámara libre en 1.ª persona (`V`)
*Bosque procedural de pinos, portal/arco antiguo, colinas verdes, picos nevados y lago reflectante.*

![Aetheria MMO Mundo Abierto](release_v3.4.0/screenshots/09_aetheria_mmo_world.jpg)
![Aetheria MMO Primera Persona](release_v3.4.0/screenshots/10_aetheria_mmo_firstperson.jpg)

### 3. Doom 3D GPU GLSL (`1,830.0 FPS` · `54.5 KB`)
*Raycasting 3D y reflejos de suelo ejecutados íntegramente en GLSL sobre OpenGL 3.3 Core a `1264×681`.*

![Doom 3D GPU GLSL](release_v3.4.0/screenshots/08_doom_3d_gpu_glsl.jpg)

### 4. OpenGL 3.3 Core — PBR Raymarcher (`296.0 FPS`) y Multi-Scene (`494.0 FPS`)
*Toroide dorado PBR, esferas reflectantes, agujero negro, ciudad cyberpunk y cristal intercambiables con `1/2/3/4`.*

![OpenGL 3.3 PBR Raymarcher](release_v3.4.0/screenshots/05_opengl33_pbr_raymarcher.jpg)
![OpenGL 3.3 Multi-Scene](release_v3.4.0/screenshots/07_opengl33_multiscene.jpg)

### 5. Vulkan 1.4 Baremetal (`51.5 KB` · `0 SDK / 0 Headers`)
*Carga dinámica directa de `vulkan-1.dll` con swapchain real en `Intel(R) Graphics` (`1008×601`, `60.0 FPS`).*

![Vulkan 1.4 Baremetal](release_v3.4.0/screenshots/06_vulkan14_baremetal.png)

### 6. Clásicos retro en Win32 CPU (R-Type & Doom 3D)
*De consola ASCII hasta motor 3D texturizado `640×400` con mapa `32×32`, minimapa, enemigos y HUD, además de R-Type Arcade.*

![R-Type Arcade](release_v3.4.0/screenshots/04_rtype_arcade.png)
![Doom 3D HD CPU](release_v3.4.0/screenshots/03_doom_3d_hd_cpu.jpg)
![Doom 3D Textured](release_v3.4.0/screenshots/02_doom_3d_textured.jpg)
![Doom 3D ASCII](release_v3.4.0/screenshots/01_doom_3d_ascii.png)

---

## Cómo compilar cualquiera de los ejemplos

```powershell
# Ejemplo: Aetheria MMO v6 (OpenGL 3.3 Core)
.\bin\uplc.exe build examples\upl_mmo_demo_gl.upl -o examples\upl_mmo_demo_gl.upl.c --emit-c
gcc -std=c99 -O2 -s -Icompiler/runtime examples\upl_mmo_demo_gl.upl.c -o examples\upl_mmo_v6_ogre_face.exe -lopengl32 -lgdi32 -luser32 -lm -mwindows

# Ejemplo: Vulkan 1.4 Baremetal (0 SDK)
.\bin\uplc.exe build examples\upl_vulkan_baremetal.upl -o examples\upl_vulkan_baremetal.upl.c --emit-c
gcc -std=c99 -O2 -s -Icompiler/runtime examples\upl_vulkan_baremetal.upl.c -o examples\upl_vulkan_baremetal.exe -lgdi32 -luser32 -lm -mwindows
```

*(Nota: **UPL+ v3.4.0** se mantiene en verificación local y **no** se ha publicado todavía en GitHub hasta confirmación explícita.)*

