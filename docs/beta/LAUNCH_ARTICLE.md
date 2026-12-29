# Un solo AST, cuatro destinos nativos (31 B a 75 KB) y diez idiomas humanos: así es UPL+ Beta

> **Alcance honesto desde la primera línea:** UPL+ tiene dos modos. Los **backends directos Zero-GCC** (`PE32+`, `ELF64`, `WASM`, `.bin` plano) compilan un subconjunto de sistemas (`i32`, `bool`, funciones, recursión, `if`/`while`, consola, GUI Win32 e intrínsecos de CPU) sin compilador externo. Los proyectos grandes con `struct`, `f64`, punteros `*T` o bloques `embed { ... }` en C99 pasan por el compilador *self-hosted* `uplc_stage1` (que emite ANSI C99 vía GCC). Todo lo de abajo está medido y es reproducible.

**Enlaces:** [Repositorio GitHub](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL) · [Release `v1.0-beta` (`UPL-Plus-Beta-Release-v1.0.zip`)](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL/releases)  
**Tags:** `#compilers` `#webassembly` `#showdev` `#systems`

---

## Por qué existe UPL+

1. **Ejecutables diminutos, instantáneos y sin dependencias:** compila herramientas, demos o juegos portables de unos kilobytes que se copian en un pendrive o se envían por correo sin instalar SDKs de 10 GB ni runtimes pesados.
2. **Programación nativa en tu propio idioma humano:** 10 idiomas troncales (`EN, ES, FR, PT, DE, RU, ZH, KO, JA, HI`) convergen sin conflictos (`conflicts = 0`) al mismo AST. El mismo programa escrito en español, japonés, hindi o inglés produce **exactamente los mismos bytes de código máquina**.
3. **Un compilador pequeño y legible sin cajas negras:** puedes seguir una línea desde el lexer hasta los opcodes `PE32+` / `ELF64` / `WASM` / bare-metal en una tarde.

---

## Resultados medidos (cero compilador externo en destinos directos)

| Destino | Formato | Tamaño medido | Verificado en vivo en |
|---|---|---|---|
| Windows x86_64 | `PE32+` (`.exe`, IAT 3 DLLs) | `1,024–3,072 B` | Silicio Windows x86_64 (`361/361` cero tolerancia) |
| Linux x86_64 | `ELF64` (`syscall` `0F 05`, cero `libc`) | `161–604 B` | `Linux 6.6.87.2-microsoft-standard-WSL2 x86_64` (`5/5`) |
| WebAssembly | `.wasm` (LEB128, cero Emscripten) | `40–259 B` | V8 / Node.js `WebAssembly.instantiate` (`5/5`) |
| Bare-Metal | `.bin` plano x86_64 (`0 B` cabecera) | `31–158 B` | Memoria ejecutable cruda con `RDTSC` (`4/4`) |

Salida real ejecutada en Linux 6.6:

```text
[RUN] ret42.elf                (161B) exit=42  out=''
[RUN] hello_elf.elf            (213B) exit=0   out='UPL+ ELF64 syscall (0F 05)!'
[RUN] fact_from_pascal.elf     (444B) exit=120 out='Pascal Fact(5) = 120'
[RUN] fib_sum_from_pascal.elf  (595B) exit=55  out='Pascal sum(1..10) = 55'
[RUN] gcd_from_pascal.elf      (604B) exit=27  out='GCD(48,18)=6 GCD(1071,462)=21'
```

Isomorfismo bit a bit entre los **10 idiomas humanos + Pascal absorbido (`pas2upl.exe`)**:

```text
[ISO] PE32+ .text CRC32=0x4FC57970 | ELF64 .text CRC32=0xA8BE23FE | WASM CRC32=0x70E86AC0
[PASS] Z2: Isomorfismo bit-a-bit 10 idiomas + Pascal (PE/ELF/WASM) -> 33/33 (100.000%)
```

---

## Dos juegos reales en OpenGL GPU (~75 KB cada uno)

Sin Unity, sin Unreal y sin DLLs extra (`opengl32.dll` + `winmm.dll` dinámicos, con modo silencioso limpio si falta `assets/`):

- **Electronic Sensations 3D (`75,776 B`)** — carreras antigravedad en circuito orbital 3D con 6 naves, túneles cibernéticos, rascacielos de neón, saltos, colisiones con chispas 3D, cámara exterior/cabina y *Beat Sync Boost*.
- **Starlight Vanguard v2.0 (`72,192 B`)** — shoot-'em-up horizontal de 3 fases con planetas anillados, asteroides, escudo circular, *Force Pod* acoplable, *Wave Beam* cargado y 3 jefes distintos.

![Electronic Sensations 3D en OpenGL GPU](../../games/screenshots/electronic_sensations_3d.png)
![Starlight Vanguard v2.0 en OpenGL GPU](../../games/screenshots/starlight_vanguard.png)

Banda sonora original: ***Electronic Sensations*** de Noxferion (Jose Manuel Moreno).

---

## Qué falta todavía (siguiente etapa)

- Unificar `struct`, `f64`, punteros `*T` y arrays en el backend directo Zero-GCC para prescindir de GCC también en proyectos grandes.
- Ampliar `std_ext/` solo con lo esencial (entrada limpia, red básica y utilidades 2D/3D pequeñas).
- Seguir ampliando `pas2upl` más allá del subconjunto estructurado actual de Pascal.

**Enlaces:** [Repositorio GitHub](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL) · [Release `v1.0-beta` (`UPL-Plus-Beta-Release-v1.0.zip`)](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL/releases)  
**Autor:** Noxferion / Jose Manuel Moreno — *Built from zero in Spain.*

