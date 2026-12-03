# UPL+: Universal Polyglot Layer Plus â€” Systems Programming Language & Toolchain
## Lenguaje de ProgramaciÃ³n de Sistemas Determinista y Compilador Nativo C99
### High-Performance Deterministic Systems Language & Standalone C99 Native Compiler

**Autor / Author:** JosÃ© Manuel Moreno (Noxferion)  
**VersiÃ³n / Version:** 2.4.0-Release (Sovereign Systems & Tier-1 Upstream Verification Edition)  
**Licencia / License:** Apache License 2.0 (Open Core) â€” AutorÃ­a y especificaciÃ³n tÃ©cnica registradas en SafeCreative

[![CI Native Tests](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL/actions/workflows/ci.yml)
[![Release: v2.3.0](https://img.shields.io/badge/Release-v2.4.0--Sovereign%20Systems-blue.svg)](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL/releases/tag/v2.3.0)
[![License: Apache 2.0](https://img.shields.io/badge/License-Apache%202.0-blue.svg)](LICENSE)
[![SafeCreative Protected](https://img.shields.io/badge/SafeCreative-Obra%20Protegida-blue.svg)](https://www.safecreative.org)
[![Language Specification](https://img.shields.io/badge/Spec-Formal%20EBNF%20v2.3.0-green.svg)](docs/SPEC_GRAMATICA_Y_SISTEMA_TIPOS.md)
[![Compiler Architecture](https://img.shields.io/badge/Compiler-Dragon%20Book%20Pipeline-blue.svg)](docs/ARQUITECTURA_COMPILADOR.md)
[![Verification Suite](https://img.shields.io/badge/Tests-8%2F8%20Suites%20PASS-brightgreen.svg)](docs/SUITE_DE_PRUEBAS.md)
[![Package Manager](https://img.shields.io/badge/Package%20Manager-upl__pm%20(34%20Modules)-purple.svg)](tools/upl_pm.c)
[![C99 Transpiler](https://img.shields.io/badge/Transpiler-c2upl%20(C99%20to%20UPL%2B)-orange.svg)](tools/c2upl.c)
[![Python Dependency](https://img.shields.io/badge/Python-0%25%20(Pure%20C99)-lightgrey.svg)](#-toolchain-aut%C3%B3noma-cero-dependencias)

> **COMUNICADO TÃ‰CNICO Y DE PROPIEDAD INTELECTUAL:**  
> ***UPL+*** *(Universal Polyglot Layer Plus)* es una tecnologÃ­a de sistemas protegida legalmente en **SafeCreative**. La arquitectura del compilador (`compiler/`), la especificaciÃ³n de gramÃ¡tica formal EBNF (`docs/SPEC_GRAMATICA_Y_SISTEMA_TIPOS.md`), los motores de aritmÃ©tica exacta COMP-3 BCD y los mÃ³dulos de protecciÃ³n de memoria estÃ¡n reservados conforme a las leyes internacionales de propiedad intelectual.

---

<p align="center">
  <img src="assets/logo_upl_oficial.png" alt="UPL Official Logo" width="220"/><br/>
  <img src="assets/upl_banner.jpg" alt="UPL+ Systems Programming Language Banner" width="850"/>
</p>

---

### âš¡ 30-Second Quickstart (Zero-Leak Kernel Telemetry)

Save as [`examples/quickstart_30s.upl`](examples/quickstart_30s.upl) and run it directly with `uplc`â€”demonstrating direct Win32/POSIX OS syscall interop and deterministic handle/FD reclamation (`delta = 0`):

```upl
module quickstart_30s;

embed "c" {
#include <stdio.h>
#include <stdint.h>
#ifdef _WIN32
  #define WIN32_LEAN_AND_MEAN
  #include <windows.h>
  static uint32_t get_handle_count(void) {
      DWORD c = 0;
      GetProcessHandleCount(GetCurrentProcess(), &c);
      return (uint32_t)c;
  }
#else
  #include <dirent.h>
  #include <fcntl.h>
  #include <unistd.h>
  static uint32_t get_handle_count(void) {
      DIR *d = opendir("/proc/self/fd");
      if (!d) d = opendir("/dev/fd");
      if (!d) return 0;
      uint32_t count = 0;
      while (readdir(d) != NULL) count++;
      closedir(d);
      return count;
  }
#endif
}

pub fn main() -> i32 {
    embed "c" {
        uint32_t before = get_handle_count();
        printf("[UPL+ Quickstart] Baseline kernel handles: %u\n", before);

#ifdef _WIN32
        for (int i = 0; i < 250; i++) {
            HANDLE ev = CreateEventW(NULL, TRUE, FALSE, NULL);
            if (ev) CloseHandle(ev); // Deterministic LIFO cleanup
        }
#else
        for (int i = 0; i < 250; i++) {
            int fd = open("/dev/null", O_RDONLY);
            if (fd >= 0) close(fd); // Deterministic FD cleanup
        }
#endif

        uint32_t after = get_handle_count();
        printf("[UPL+ Quickstart] After 250 cycles: %u (delta = %d)\n",
               after, (int)(after - before));
    }
    return 0;
}
```

```bash
# Audit & run in one step:
./bin/uplc.exe audit examples/quickstart_30s.upl
./bin/uplc.exe run examples/quickstart_30s.upl
```

---

### ðŸ† Ãndice Maestro de Casos de Ã‰xito Verificados (Tier-1 Upstream & WebAssembly)
Cada entrada incluye una auditorÃ­a nativa `.upl`, pruebas de regresiÃ³n y un parche quirÃºrgico `.diff` verificado contra el repositorio upstream:

| Caso / Proyecto | Hallazgo & SoluciÃ³n Verificada | Evidencia & Parche |
|---|---|---|
| **microsoft/PowerToys #52414** | Fix de visibilidad del cursor en *AutoHideCursor* sobre ventanas elevadas como el Administrador de Tareas (`Taskmgr.exe` / UIPI) mediante polling `GetCursorPos` en `AutoHideCursorState.h` | [`15_powertoys_52414_autohidecursor_uipi_taskmgr`](Proyectos_en_Revision/15_powertoys_52414_autohidecursor_uipi_taskmgr/) |
| **microsoft/PowerToys #51077** | Suite de estabilidad multi-causa para *Mouse Without Borders*: reconexiÃ³n tras suspensiÃ³n/bloqueo, fallback de `InputInjector` a `SendInput`, fix de `Name2IP` (`System.String[]`), proceso duplicado en `Worker.cs` y tiles UI | [`14_powertoys_51077_mwb_stability_suite`](Proyectos_en_Revision/14_powertoys_51077_mwb_stability_suite/) |
| **microsoft/PowerToys #51448** | Fuga de ~10,000 handles/dÃ­a (ratio 3:2:1) en modo servicio `SYSTEM` â€” mitigada con reclamaciÃ³n determinista LIFO en `NativeMethods.cs` | [`02_powertoys_51448_system_handle_leak`](Proyectos_en_Revision/02_powertoys_51448_system_handle_leak/) |
| **microsoft/PowerToys #50647** | Fuga de objetos GDI (`HICON`) en *Workspaces* verificada en vivo con `GetGuiResources` | [`05_powertoys_50647_gdi_icon_leak`](Proyectos_en_Revision/05_powertoys_50647_gdi_icon_leak/) |
| **microsoft/PowerToys #51546** | Limitador lock-free $O(1)$ (Token Bucket) en `AppExtensionHost.LogMessage` para frenar picos de CPU/I/O por IPC en Command Palette | [`06_powertoys_51546_cmdpal_extension_rate_limit`](Proyectos_en_Revision/06_powertoys_51546_cmdpal_extension_rate_limit/) |
| **GH-Bot-Radar (WebAssembly + CLI)** | Motor de telemetrÃ­a consultiva anti-bots de GitHub compilado a WebAssembly y CLI nativa con ventana conductual de 5 dÃ­as | [`gh_bot_radar_cli.upl`](examples/gh_bot_radar_cli.upl) Â· [App Web](https://cyberenigma-lgtm.github.io/gh-bot-radar/) |
| **dotnet/runtime #136284, #135997, #136152, #126908** | Fugas de memoria no administrada (`CoTaskMem`, delegados Mono, sockets HTTP/2, heap Wasm) | [`Proyectos_en_Revision/01..07`](Proyectos_en_Revision/) |
| **dotnet/runtime #101022, #128401, #131659, #138322** | Fuga `HttpListener` WebSocket, deadlock `perfmap` en CoreCLR GC, OOM en cgroups y `ThreadAbort` en Mono Wasm | [`Proyectos_en_Revision/09..12`](Proyectos_en_Revision/) |

---

### âš¡ INSTALACIÃ“N RÃPIDA (ANTIGRAVITY IDE / VS CODE / NOTEPAD++)
Todo el ecosistema estÃ¡ completamente autocontenido en este repositorio:

1. **ExtensiÃ³n Oficial para Antigravity IDE y VS Code (v2.3.0):**
   - Genera e instala el paquete oficial con 1 clic ejecutando [`extensions/instalar_extension.bat`](extensions/instalar_extension.bat), o instala directamente el VSIX generado (`antigravity-ide --install-extension extensions/upl-vscode/upl-lang-2.3.0.vsix`).
2. **Soporte para Notepad++:**
   - Importa el archivo [`extensions/notepadpp/upl_notepadpp.xml`](extensions/notepadpp/upl_notepadpp.xml) desde *Idioma -> Definir idioma -> Importar*.
3. **Compilador y EjecuciÃ³n InstantÃ¡nea:**
   - Compilar y ejecutar en 1 paso: `bin/uplc.exe run examples/demo_pantalla_dvtrga.upl`
4. **Motor de Videojuegos 2D/3D (v2.1.1 Game Dev Edition):**
   - Inicializar nuevo entorno de juego nativo: `bin/uplc.exe init-game MiJuego3D`
   - CompilaciÃ³n y ejecuciÃ³n a 60 FPS con 1 clic: `cd MiJuego3D && jugar.bat`
5. **DocumentaciÃ³n CanÃ³nica:**
   - ðŸ“– [Manual Oficial Completo de UPL+](docs/MANUAL_OFICIAL_DEL_LENGUAJE_UPL.md) (CapÃ­tulos, MÃ³dulos, Errores y Soluciones).
   - ðŸŒ [Tabla Maestra de Palabras Clave en 9 Idiomas](docs/TABLA_MAESTRA_9_IDIOMAS_UPL.md).

---

<p align="center">
  <b>Idioma / Language:</b><br/>
  <a href="#-espaÃ±ol---especificaciÃ³n-tÃ©cnica-de-upl">ðŸ‡ªðŸ‡¸ <b>EspaÃ±ol</b></a> &nbsp;|&nbsp; 
  <a href="#-english---upl-technical-specification">ðŸ‡¬ðŸ‡§ <b>English</b></a>
</p>

---

## ðŸ‡ªðŸ‡¸ [EspaÃ±ol] - EspecificaciÃ³n TÃ©cnica de UPL+

### ðŸŒŸ Novedades Destacadas en la VersiÃ³n 2.3.0 (Sovereign Systems & Tier-1 Upstream Verification Edition)
* ðŸ” **Motor Nativo de AuditorÃ­a EstÃ¡tica Formal (`uplc audit`):** Subcomando integrado `uplc audit <archivo.upl> [-o reporte.md]` que audita ciclo de vida de recursos LIFO, jerarquÃ­a de bloqueos e inmutabilidad global para Pull Requests tÃ©cnicos.
* ðŸ”‘ **Propiedad Lineal y Afinidad (`own` / `propio`, `move` / `mover`):** Calificadores para punteros y handles del kernel que obligan a liberaciÃ³n determinista mediante `defer` / `posponer`.
* ðŸ”’ **JerarquÃ­a Anti-Deadlock (`lock_rank` / `rango_bloqueo` y `modules/std/sync`):** OrdenaciÃ³n estricta de rangos en mutexes para impedir inversiones ABBA.
* ðŸ§Š **Inmutabilidad Profunda Compartida (`shared readonly` / `compartido solo_lectura`):** GarantÃ­a de estado estÃ¡tico inmutable entre hilos.
* ðŸŒ€ **Arenas y BÃºferes Acotados $O(1)$ (`modules/std/ring`, `modules/std/slab`):** BÃºferes circulares con auto-desalojo determinista sin `malloc` dinÃ¡mico y asignadores Slab alineados a 4 KB.
* ðŸ›°ï¸ **Radar Anti-Bots de GitHub (`modules/net/gh_bot_radar` + WebAssembly):** Herramienta real de telemetrÃ­a consultiva resistente a falsos positivos con **vigilancia conductual de 5 dÃ­as** ([App Web en Vivo](https://cyberenigma-lgtm.github.io/gh-bot-radar/) Â· [Repo Independiente](https://github.com/cyberenigma-lgtm/gh-bot-radar)).
* ðŸ›¡ï¸ **CatÃ¡logo Ampliado a 34 MÃ³dulos Certificados SHA-256 (`upl_pm verify`):** Incluye tambiÃ©n CriptografÃ­a SHA-256 en silicio (`std/crypto`), Canales MPSC (`std/channel`), Tensores GEMM (`std/tensor`) y los 15 casos de auditorÃ­a en [`Proyectos_en_Revision/`](Proyectos_en_Revision/).

> [!NOTE]
> **ðŸš§ PrÃ³xima Release `v2.4.0` (En EvoluciÃ³n y Testing Local):** Estamos validando en `main` la exportaciÃ³n **SARIF v2.1.0** (`uplc audit --format sarif`), el destino directo **`--target wasm32`**, los subcomandos unificados **`uplc mlasm`** (MultiLang-ASM), **`uplc cobol`** (NeuroCOBOL) y **`uplc urep`**, el servidor MCP **`upl_mcp`** (`upl_audit`), e instaladores de 1 lÃ­nea (`install.sh` / `install.ps1`). Consulta el estado y checklist de pruebas en [`docs/ROADMAP_v2.4.0.md`](docs/ROADMAP_v2.4.0.md). La release estable publicada sigue siendo [**v2.3.0**](https://github.com/cyberenigma-lgtm/UNIVERSAL-POLYGLOT-LAYER-UPL/releases/tag/v2.3.0).

---

### ðŸ“Œ DescripciÃ³n General
**UPL+ (Universal Polyglot Layer Plus)** es un lenguaje de programaciÃ³n de sistemas compilado, fuertemente tipado y de alto rendimiento. Ha sido diseÃ±ado para desarrollo de bajo nivel, firmware, utilidades de control de memoria del sistema operativo y cÃ¡lculo financiero determinista.

El compilador oficial (`uplc`) estÃ¡ implementado Ã­ntegramente en **ANSI C99 estÃ¡ndar**, sin dependencias de Python, mÃ¡quinas virtuales, intÃ©rpretes ni runtimes de recolecciÃ³n de basura (GC). Compila cÃ³digo fuente `.upl` a cÃ³digo intermedio C99 optimizado y genera ejecutables binarios nativos de 64 bits utilizando compiladores estÃ¡ndar del sistema (`gcc` o `clang`).

---

### ðŸ›ï¸ CaracterÃ­sticas de IngenierÃ­a

#### 1. GramÃ¡tica BilingÃ¼e Unificada (InglÃ©s / EspaÃ±ol)
El analizador lÃ©xico procesa de forma nativa e idÃ©ntica las palabras clave en ambos idiomas a nivel de token, permitiendo redactar cÃ³digo tÃ©cnico en espaÃ±ol o en inglÃ©s sin traductores intermediarios:

| SemÃ¡ntica | Token LÃ©xico | Palabra Clave (EN) | Palabra Clave (ES) |
|---|---|---|---|
| Espacio de nombres | `TOK_MODULE` | `module` | `modulo` |
| ImportaciÃ³n | `TOK_IMPORT` | `import` | `importar` |
| Estructuras | `TOK_STRUCT` | `struct` | `estructura` |
| Enumeraciones | `TOK_ENUM` | `enum` | `enumeracion` |
| Modificador pÃºblico | `TOK_PUB` | `pub` | `publico` |
| FunciÃ³n | `TOK_FN` | `fn` | `funcion` |
| Variable inmutable | `TOK_LET` | `let` | `sea` |
| Mutabilidad explÃ­cita | `TOK_MUT` | `mut` | `mut` |
| Constantes | `TOK_CONST` | `const` | `constante` |
| Control condicional | `TOK_IF`, `TOK_ELSE` | `if`, `else` | `si`, `sino` |
| Bucles de iteraciÃ³n | `TOK_WHILE`, `TOK_FOR` | `while`, `for` | `mientras`, `para` |
| Retorno | `TOK_RETURN` | `return` | `retornar` |
| GestiÃ³n determinista LIFO | `TOK_DEFER` | `defer` | `diferir / posponer` |
| Coincidencia de patrones O(1) | `TOK_MATCH` | `match` | `segun` |
| Cast explÃ­cito | `TOK_AS` | `as` | `como` |
| Bloque C nativo | `TOK_EMBED` | `embed` | `incrustar` |
| Ensamblador inline | `TOK_ASM` | `asm` | `ensamblador` |

#### 2. AritmÃ©tica Decimal Exacta (COMP-3 Packed Decimal BCD)
Soporte de tipos `comp3(precision, escala)` para eliminar por completo los errores de redondeo derivados de la representaciÃ³n binaria IEEE-754 en cÃ¡lculos financieros y de balance contable. La aritmÃ©tica se ejecuta mediante un motor de software determinista en BCD empaquetado (4 bits por dÃ­gito con nibbles de signo `0x0C` positivo y `0x0D` negativo).

#### 3. Asignador de Memoria por Arenas (Arena Allocator)
El compilador utiliza `UPL_Arena` para asignar todos los nodos del Ãrbol de Sintaxis Abstracta (AST) e identificadores en bloques contiguos de 64 KB, eliminando la fragmentaciÃ³n de la memoria del compilador y permitiendo una liberaciÃ³n instantÃ¡nea O(1) de la unidad de compilaciÃ³n completa.

#### 4. Interoperabilidad Nativa C / Win32 / POSIX
Mediante los bloques `embed "c" { ... }` o `incrustar "c" { ... }`, UPL+ puede invocar directamente funciones del sistema operativo (Win32 API, POSIX syscalls, librerÃ­as grÃ¡ficas o drivers) sin coste de Marshalling ni sobrecarga en llamadas FFI.

---

### âš™ï¸ Arquitectura del Compilador (Pipeline Dragon Book)

```mermaid
graph TD
    A["CÃ³digo Fuente .upl"] --> B["Analizador LÃ©xico: lexer.c / lexer.h"]
    B --> C["Asignador por Bloques: upl_arena.c / upl_arena.h"]
    C --> D["Analizador SintÃ¡ctico Pratt / AST: upl_parser.c / upl_ast.c"]
    D --> E["Motor AritmÃ©tico COMP-3 BCD: runtime/upl_comp3.c"]
    E --> F["Generador de CÃ³digo C99: upl_codegen.c / upl_codegen.h"]
    F --> G{"Opciones de Salida"}
    G -->|"--emit-c"| H["CÃ³digo ANSI C99 EstÃ¡ndar"]
    G -->|"Salida Binaria"| I["Compilador C del Sistema GCC/Clang -> Ejecutable Nativo"]
```

---

### ðŸš€ GuÃ­a de Inicio RÃ¡pido (EspaÃ±ol)

#### 1. CompilaciÃ³n del Toolchain
El script de compilaciÃ³n genera automÃ¡ticamente el binario del compilador `bin/uplc.exe` en su primera ejecuciÃ³n:

```bash
# En Windows (CMD o PowerShell):
upl.bat --version

# En Linux / macOS:
./upl.sh --version
```

#### 2. Opciones de CompilaciÃ³n (`uplc`)
```
Uso: uplc [subcomando|opciones] [archivo.upl]

Subcomandos:
  run <archivo.upl> Compilar y ejecutar inmediatamente
  test, probar      Ejecutar la suite integral de verificacion formal
  init <proyecto>   Inicializar nuevo proyecto UPL+ con estructura completa
  migrate <orig.c>  Transpilar codigo C99 existente a UPL+ (c2upl)
  pm, pkg           Gestor de paquetes UPL

Opciones:
  -o <salida>       Especificar nombre del binario ejecutable de salida
  -c, --emit-c      Generar solo codigo fuente C99 sin invocar el backend gcc
  --dump-ast        Imprimir el arbol de sintaxis abstracta (AST) en consola
  --dump-tokens     Imprimir la secuencia de tokens lexico bilingue
  -v, --version     Mostrar version del compilador
```

#### 3. Ejemplo de Programa en EspaÃ±ol (`hola_mundo.upl`)

```rust
modulo ejemplo;

incrustar "c" {
#include <stdio.h>
}

funcion principal() -> i32 {
    sea mut total: i32 = 0;
    sea tasa: i32 = 21;
    sea base: i32 = 1000;

    total = base + (base * tasa / 100);

    incrustar "c" {
        printf("[UPL+ NATIVO] Base: 1000, Total con IVA (21%%): %d\n", total);
    }

    retornar 0;
}
```

Compilar y ejecutar:
```bash
upl.bat -o demo.exe hola_mundo.upl
demo.exe
```

---

### ðŸ§ª Suite de VerificaciÃ³n Automatizada
El repositorio incluye un arnÃ©s de pruebas completo en `test.bat` (Windows) y `test.sh` (Linux/macOS) que valida todas las capas del compilador:

```bash
# Windows
test.bat

# Linux / macOS
./test.sh
```
* **[1/8] Lexer BilingÃ¼e:** 6/6 tests PASS.
* **[2/8] Parser Pratt & AST:** 6/6 tests PASS.
* **[3/8] Motor COMP-3 BCD:** 4/4 tests PASS.
* **[4/8] Preprocesador y Sanitizador de CÃ³digo:** 3/3 tests PASS.
* **[5/8] CompilaciÃ³n End-to-End con `uplc` y LIFO `defer`/`posponer`:** PASS (CÃ¡lculo exacto: 1000 EUR + 21% = 1210 EUR).
* **[6/8] Transpilador C99 a UPL+ (`c2upl`):** 5/5 tests PASS.
* **[7/8] Suite Maestra de MÃ³dulos de Silicio:** 28/28 tests PASS (Open Core Standard Library, Compute & Emulator Suites).
* **[8/8] Suite Soberana v2.3.0:** PASS (Enums bilingÃ¼es, CriptografÃ­a SHA-256 en Silicio, Canales Lock-Free MPSC, Tensores GEMM, `std/ring`, `std/slab`, `std/sync`, `net/gh_bot_radar`, Calculadora PolÃ­glota y verificaciÃ³n SHA-256 `upl_pm verify` sobre 34 mÃ³dulos).

<p align="center">
  <img src="assets/upl_test_launcher_screen.png" alt="UPL+ Laboratory Test Center - Suite de VerificaciÃ³n EmpÃ­rica" width="850"/><br/>
  <i>Panel Oficial de VerificaciÃ³n EmpÃ­rica Win32 Unicode (upl_test_launcher.exe) â€” CertificaciÃ³n con 100% PASS (0 fallos).</i>
</p>

---

### ðŸ”„ Transpilador Nativo C99 a UPL+ (`c2upl`)
Para facilitar la adopciÃ³n e importar cÃ³digo de bajo nivel existente sin reescribir archivos a mano, UPL+ incluye el transpilador nativo [`tools/c2upl.c`](tools/c2upl.c) (escrito en C99 puro, 0% dependencias externas):

```bash
# Compilar c2upl (si no estÃ¡ compilado previamente):
gcc -std=c99 -O2 tools/c2upl.c -o bin/c2upl.exe

# Transpilar cÃ³digo C99 a UPL+ (dialecto inglÃ©s estÃ¡ndar):
bin/c2upl.exe archivo.c -o archivo.upl

# Transpilar cÃ³digo C99 a UPL+ (dialecto espaÃ±ol nativo):
bin/c2upl.exe -l es archivo.c -o archivo.upl

# Ejecutar la suite de pruebas unitarias internas de c2upl:
bin/c2upl.exe --test
```

---

### ðŸŽ® Caso de Estudio Real: Watchdog de Memoria (Warhammer Online)
Para validar la fiabilidad de UPL+ en entornos de producciÃ³n con limitaciones de memoria severas, se implementÃ³ un monitor de supervisiÃ³n para el cliente de 32 bits de **Warhammer Online: Return of Reckoning**:
* **CÃ³digo fuente nativo:** [`tools/UPL_Memory_Guard.upl`](tools/UPL_Memory_Guard.upl)
* **CÃ³digo C estÃ¡ndar:** [`tools/ror_memory_guard.c`](tools/ror_memory_guard.c)
* **Objetivo:** Monitorear el Working Set fÃ­sico mediante `K32GetProcessMemoryInfo` y purgar pÃ¡ginas inactivas con `K32EmptyWorkingSet` al superar 1.65 GB, previniendo caÃ­das por OutOfMemory en batallas RvR de 400+ jugadores.
* **Resultado empÃ­rico medido:** ReducciÃ³n verificada del Working Set de 253 MB a 0 MB en procesos activos en menos de 1 ms.
* **Paquete distribuible:** [`dist/ror_memory_guard.zip`](dist/ror_memory_guard.zip).

---

### ðŸ›°ï¸ Utilidad Real en ProducciÃ³n: GH-Bot-Radar (Anti-Bots para Mantenedores de GitHub)
Construido en **UPL+ v2.3.0** (`own`, `defer`, `std/ring` acotado $O(1)$ y transporte nativo `WinHTTP`/POSIX), **GH-Bot-Radar** detecta granjas de *follow-farming* y cuentas automatizadas de spam en GitHub evitando falsos positivos contra desarrolladores legÃ­timos:
* **CÃ³digo del mÃ³dulo en UPL+:** [`modules/net/gh_bot_radar.upl`](modules/net/gh_bot_radar.upl) (certificado `100.0%` LIFO / `0` fugas por `uplc audit`) y CLI [`examples/gh_bot_radar_cli.upl`](examples/gh_bot_radar_cli.upl).
* **Uso Web instantÃ¡neo sin descargas (WebAssembly):** **[https://cyberenigma-lgtm.github.io/gh-bot-radar/](https://cyberenigma-lgtm.github.io/gh-bot-radar/)** *(nÃºcleo `.wasm` de 807 bytes en el navegador, cuarentena de 5 dÃ­as en `localStorage` y generador de insignia SVG para perfiles)*.
* **Repositorio autÃ³nomo y binario portable (`~97 KB`):** **[github.com/cyberenigma-lgtm/gh-bot-radar](https://github.com/cyberenigma-lgtm/gh-bot-radar)** | Paquete [`dist/gh_bot_radar_v1.0_standalone.zip`](dist/gh_bot_radar_v1.0_standalone.zip).
* **Escudos Anti-Falsos-Positivos (TelemetrÃ­a Consultiva):** 0% penalizaciÃ³n por antigÃ¼edad, protecciÃ³n de ingenieros en repositorios privados (`0` repos pÃºblicos), protecciÃ³n de autores prolÃ­ficos (`>300` repos) y de programadores activos con alto historial de *follows*, ademÃ¡s de **Mini Base de Vigilancia de 5 DÃ­as** (`gh_bot_watchlist.db`) antes de emitir veredicto sobre casos dudosos.

---
---

## ðŸ‡¬ðŸ‡§ [English] - UPL+ Technical Specification

### ðŸŒŸ What's New in Version 2.3.0 (Sovereign Systems & Tier-1 Upstream Verification Edition)
* ðŸ” **Built-in Formal Static Audit Engine (`uplc audit`):** Native `uplc audit <file.upl> [-o report.md]` subcommand auditing LIFO resource lifetimes, lock rank hierarchies, and shared state immutability.
* ðŸ”‘ **Linear Ownership & Affinity (`own` / `propio`, `move` / `mover`):** Strict resource qualifiers enforcing deterministic scope-bound cleanup via `defer` / `posponer`.
* ðŸ”’ **Static & Runtime Lock Hierarchy (`lock_rank` / `rango_bloqueo` & `modules/std/sync`):** Strict ascending rank enforcement eliminating ABBA lock-ordering deadlocks.
* ðŸ§Š **Shared Deep Immutability (`shared readonly` / `compartido solo_lectura`):** Transitive immutability guarantees for cross-thread singletons.
* ðŸŒ€ **Bounded $O(1)$ Ring Buffers & 4 KB Slab Allocators (`modules/std/ring`, `modules/std/slab`):** Deterministic auto-eviction ring buffers and page-aligned slab allocators with $O(1)$ free-lists.
* ðŸ›°ï¸ **GitHub Anti-Bot & 5-Day Watchlist Radar (`modules/net/gh_bot_radar` + WebAssembly):** False-positive-resistant advisory telemetry tool built in UPL+ v2.3.0 ([Live Browser HUD](https://cyberenigma-lgtm.github.io/gh-bot-radar/) Â· [Standalone Repo](https://github.com/cyberenigma-lgtm/gh-bot-radar)).
* ðŸ›¡ï¸ **34 SHA-256 Certified Standard & Silicon Modules (`upl_pm verify`):** Including Silicon SHA-256 (`std/crypto`), MPSC Channels (`std/channel`), GEMM Tensors (`std/tensor`), and 15 upstream verification suites in [`Proyectos_en_Revision/`](Proyectos_en_Revision/).

---

### ðŸ“Œ Overview
**UPL+ (Universal Polyglot Layer Plus)** is a compiled, strongly typed, deterministic systems programming language designed for bare-metal firmware, operating system watchdog utilities, and exact financial decimal computation.

The official compiler (`uplc`) is built entirely in **ANSI C99 standard**, with zero dependencies on Python, virtual machines, interpreters, or garbage collection runtimes. It compiles `.upl` source files directly into optimized C99 source code and generates standalone 64-bit native binaries via standard host compilers (`gcc` or `clang`).

---

### ðŸ›ï¸ Engineering Features

#### 1. Unified Bilingual Grammar (English / Spanish)
The lexical analyzer treats English and Spanish keywords identically at the token level, enabling developers to write systems-level code in either language without translation layers:

| Semantics | Lexical Token | Keyword (EN) | Keyword (ES) |
|---|---|---|---|
| Namespace | `TOK_MODULE` | `module` | `modulo` |
| Import statement | `TOK_IMPORT` | `import` | `importar` |
| Aggregated types | `TOK_STRUCT` | `struct` | `estructura` |
| Enumerations | `TOK_ENUM` | `enum` | `enumeracion` |
| Public visibility | `TOK_PUB` | `pub` | `publico` |
| Function declaration | `TOK_FN` | `fn` | `funcion` |
| Immutable variable | `TOK_LET` | `let` | `sea` |
| Explicit mutability | `TOK_MUT` | `mut` | `mut` |
| Constant | `TOK_CONST` | `const` | `constante` |
| Conditional branch | `TOK_IF`, `TOK_ELSE` | `if`, `else` | `si`, `sino` |
| Iteration loops | `TOK_WHILE`, `TOK_FOR` | `while`, `for` | `mientras`, `para` |
| Function return | `TOK_RETURN` | `return` | `retornar` |
| Type cast | `TOK_AS` | `as` | `como` |
| Inline C block | `TOK_EMBED` | `embed` | `incrustar` |
| Inline assembly | `TOK_ASM` | `asm` | `ensamblador` |

#### 2. Exact Fixed-Point Decimal Arithmetic (COMP-3 Packed Decimal BCD)
Native `comp3(precision, scale)` data types eliminate IEEE-754 binary floating-point representation drift. Operations are executed via a software-level binary-coded decimal (BCD) engine (4 bits per digit, sign nibbles `0x0C` for positive, `0x0D` for negative).

#### 3. Memory Arena Allocator
The compiler utilizes `UPL_Arena` to allocate all Abstract Syntax Tree (AST) nodes and string identifiers in contiguous 64 KB blocks. This guarantees $O(1)$ allocation times, zero heap fragmentation, and instant unit deallocation.

#### 4. Direct C / Win32 / POSIX Interoperability
Using `embed "c" { ... }`, developers can directly invoke operating system APIs (Win32 API, POSIX system calls, hardware registers) with zero marshalling overhead.

---

### âš™ï¸ Compiler Architecture (Dragon Book Pipeline)

```mermaid
graph TD
    A["Source Code .upl"] --> B["Lexical Analyzer: lexer.c / lexer.h"]
    B --> C["Arena Allocator: upl_arena.c / upl_arena.h"]
    C --> D["Pratt Parser & AST: upl_parser.c / upl_ast.c"]
    D --> E["COMP-3 BCD Decimal Engine: runtime/upl_comp3.c"]
    E --> F["C99 Code Generator: upl_codegen.c / upl_codegen.h"]
    F --> G{"Output Options"}
    G -->|"--emit-c"| H["ANSI C99 Standard Source"]
    G -->|"Binary Output"| I["Host C Compiler GCC/Clang -> Standalone Native Executable"]
```

---

### ðŸš€ Quickstart Guide (English)

#### 1. Building the Toolchain
The driver automatically compiles `bin/uplc.exe` upon its first run:

```bash
# On Windows (CMD or PowerShell):
upl.bat --version

# On Linux / macOS:
./upl.sh --version
```

#### 2. Compiler Options (`uplc`)
```
Usage: uplc [options] <source.upl>

Options:
  -o <output>       Specify the output executable binary filename
  -c, --emit-c      Emit ANSI C99 source code only (without invoking gcc)
  --dump-ast        Print the Abstract Syntax Tree (AST) to console
  --dump-tokens     Print the bilingual token stream to console
  -v, --version     Show compiler version
```

#### 3. Sample Program in English (`hello_world.upl`)

```rust
module example;

embed "c" {
#include <stdio.h>
}

pub fn main() -> i32 {
    let mut total: i32 = 0;
    let base: i32 = 1000;
    let tax_rate: i32 = 21;

    total = base + (base * tax_rate / 100);

    embed "c" {
        printf("[UPL+ NATIVE] Base: 1000, Total with Tax (21%%): %d\n", total);
    }

    return 0;
}
```

Compile and run:
```bash
upl.bat -o demo.exe hello_world.upl
demo.exe
```

---

### ðŸ§ª Automated Verification Suite
Run the full test harness to validate all compiler stages on Windows or Linux/macOS:

```bash
# Windows
test.bat

# Linux / macOS
./test.sh
```
* **[1/8] Bilingual Lexer:** 6/6 tests PASS.
* **[2/8] Pratt Parser & AST:** 6/6 tests PASS.
* **[3/8] COMP-3 BCD Engine:** 4/4 tests PASS.
* **[4/8] Source Code Preprocessor & Sanitizer:** 3/3 tests PASS.
* **[5/8] End-to-End Compilation & LIFO `defer`:** PASS (Exact tax calculation: 1000 EUR + 21% = 1210 EUR).
* **[6/8] C99 to UPL+ Transpiler (`c2upl`):** 5/5 tests PASS.
* **[7/8] Silicon Modules Master Suite:** 28/28 tests PASS.
* **[8/8] Sovereign v2.3.0 Suite:** PASS (Bilingual Enums, Silicon SHA-256 Crypto, Lock-Free MPSC Channels, GEMM Tensors, `std/ring`, `std/slab`, `std/sync`, `net/gh_bot_radar`, Polyglot Calculator & `upl_pm verify` across 34 modules).

---

### ðŸ”„ Native C99 to UPL+ Transpiler (`c2upl`)
To accelerate adoption and import existing low-level C codebase without manual rewriting, UPL+ includes the standalone transpiler [`tools/c2upl.c`](tools/c2upl.c) (built in standard C99, 0% external dependencies):

```bash
# Compile c2upl (if not already compiled):
gcc -std=c99 -O2 tools/c2upl.c -o bin/c2upl.exe

# Transpile C99 to standard UPL+ (English keywords by default):
bin/c2upl.exe source.c -o source.upl

# Transpile C99 to native Spanish UPL+:
bin/c2upl.exe -l es source.c -o source.upl

# Run internal unit test suite:
bin/c2upl.exe --test
```

---

### ðŸŽ® Real-World Case Study: Warhammer Online Memory Watchdog
A background memory guard for the 32-bit *Warhammer Online: Return of Reckoning* game client:
* **Native Source:** [`tools/UPL_Memory_Guard.upl`](tools/UPL_Memory_Guard.upl)
* **Standard C Source:** [`tools/ror_memory_guard.c`](tools/ror_memory_guard.c)
* **Mechanism:** Queries physical working set via `K32GetProcessMemoryInfo` and flushes inactive pages with `K32EmptyWorkingSet` when memory exceeds 1.65 GB, mitigating 32-bit OutOfMemory crashes in high-density 400+ player RvR battles.
* **Empirical Metric:** Measured physical working set drop from 253 MB to 0 MB in under 1 ms.
* **Package:** [`dist/ror_memory_guard.zip`](dist/ror_memory_guard.zip).

---

### ðŸ›°ï¸ Real-World Tooling Showcase: GH-Bot-Radar (Anti-Bot & 5-Day Watchlist)
Built in **UPL+ v2.3.0** (`own`, `defer`, bounded $O(1)$ `std/ring`, and native `WinHTTP`/POSIX transport), **GH-Bot-Radar** helps open-source maintainers detect follow-farming and automated spam accounts without penalizing real developers:
* **UPL+ Source Module & CLI:** [`modules/net/gh_bot_radar.upl`](modules/net/gh_bot_radar.upl) (`100.0%` deterministic LIFO cleanup / `0` leaks via `uplc audit`) and [`examples/gh_bot_radar_cli.upl`](examples/gh_bot_radar_cli.upl).
* **Live Zero-Install Browser App (WebAssembly):** **[https://cyberenigma-lgtm.github.io/gh-bot-radar/](https://cyberenigma-lgtm.github.io/gh-bot-radar/)** *(807-byte `.wasm` core in the browser, `localStorage` 5-day quarantine DB, and 1-click GitHub Profile Badge generator)*.
* **Standalone Repository & Portable Bundle:** **[github.com/cyberenigma-lgtm/gh-bot-radar](https://github.com/cyberenigma-lgtm/gh-bot-radar)** | [`dist/gh_bot_radar_v1.0_standalone.zip`](dist/gh_bot_radar_v1.0_standalone.zip).
* **False-Positive-Resistant Design (Read-Only Advisory Telemetry):** 0% account-age penalty, shields for private-repo engineers (`0` public repos), prolific OSS maintainers (`>300` repos), and active coders with high historical `following`, plus a **5-Day Behavioral Quarantine (`gh_bot_watchlist.db`)** before flagging uncertain accounts.

---

## ðŸŒ DocumentaciÃ³n MultilingÃ¼e / Multilingual Documentation

La documentaciÃ³n oficial de UPL+ estÃ¡ disponible en 5 idiomas / Official UPL+ documentation is available in 5 languages:

| Idioma / Language | Inicio RÃ¡pido | Arquitectura | Sintaxis |
|-------------------|---------------|--------------|---------|
| ðŸ‡ªðŸ‡¸ **EspaÃ±ol** | [GuÃ­a de Sintaxis](docs/GUIA_OFICIAL_SINTAXIS_Y_COMANDOS_UPL.md) | [Arquitectura](docs/ARQUITECTURA_COMPILADOR.md) | [GramÃ¡tica](docs/SPEC_GRAMATICA_Y_SISTEMA_TIPOS.md) |
| ðŸ‡¬ðŸ‡§ **English** | [Quickstart](docs/en/QUICKSTART.md) | [Architecture](docs/en/COMPILER_ARCHITECTURE.md) | [Syntax](docs/en/SYNTAX_AND_GRAMMAR.md) |
| ðŸ‡¨ðŸ‡³ **ä¸­æ–‡** | [å¿«é€Ÿå…¥é—¨](docs/zh/QUICKSTART.md) | [ç¼–è¯‘å™¨æž¶æž„](docs/zh/COMPILER_ARCHITECTURE.md) | [è¯­æ³•è§„èŒƒ](docs/zh/SYNTAX_AND_GRAMMAR.md) |
| ðŸ‡«ðŸ‡· **FranÃ§ais** | [DÃ©marrage Rapide](docs/fr/QUICKSTART.md) | [Architecture](docs/fr/COMPILER_ARCHITECTURE.md) | [Syntaxe](docs/fr/SYNTAX_AND_GRAMMAR.md) |
| ðŸ‡µðŸ‡¹ **PortuguÃªs** | [InÃ­cio RÃ¡pido](docs/pt/QUICKSTART.md) | [Arquitetura](docs/pt/COMPILER_ARCHITECTURE.md) | [Sintaxe](docs/pt/SYNTAX_AND_GRAMMAR.md) |

ðŸ“š **[â†’ Ãndice Completo de DocumentaciÃ³n / Full Documentation Index](docs/INDEX.md)**

---

## ðŸ“ Estructura del Repositorio / Repository Layout

```
UNIVERSAL-POLYGLOT-LAYER-UPL/
â”œâ”€â”€ assets/                    # Identidad grÃ¡fica oficial (upl_banner.jpg, logo)
â”œâ”€â”€ bin/                       # Binarios compilados (uplc.exe, c2upl.exe, test_*.exe)
â”œâ”€â”€ compiler/                  # CÃ³digo fuente del compilador en C99 / Compiler sources
â”‚   â”œâ”€â”€ lexer.c / lexer.h      # Analizador lÃ©xico bilingÃ¼e / Lexical analyzer
â”‚   â”œâ”€â”€ upl_arena.c / .h       # Asignador de memoria por bloques / Memory arena
â”‚   â”œâ”€â”€ upl_ast.c / .h         # Estructuras del AST / Abstract Syntax Tree
â”‚   â”œâ”€â”€ upl_parser.c / .h      # Parser de descenso recursivo y Pratt / Parser
â”‚   â”œâ”€â”€ upl_codegen.c / .h     # Generador de cÃ³digo C99 / C99 code emitter
â”‚   â”œâ”€â”€ runtime/upl_comp3.c/.h # Motor decimal BCD COMP-3 / Decimal engine
â”‚   â””â”€â”€ main.c                 # Driver de la toolchain (CLI) / Main driver
â”œâ”€â”€ dist/                      # Paquetes y herramientas distribuidas (.zip)
â”œâ”€â”€ docs/                      # Especificaciones tÃ©cnicas formales / Tech specs
â”‚   â”œâ”€â”€ SPEC_GRAMATICA_Y_SISTEMA_TIPOS.md  # GramÃ¡tica formal EBNF / Formal grammar
â”‚   â”œâ”€â”€ ARQUITECTURA_COMPILADOR.md          # Pipeline Dragon Book detallado
â”‚   â”œâ”€â”€ CASO_ESTUDIO_WARHAMMER_MEMORY_GUARD.md # Caso de uso Win32 / Win32 case study
â”‚   â””â”€â”€ SUITE_DE_PRUEBAS.md                 # DocumentaciÃ³n del arnÃ©s / Test harness
â”œâ”€â”€ examples/                  # Programas de ejemplo en sintaxis UPL+
â”œâ”€â”€ modules/std/               # MÃ³dulos de la librerÃ­a estÃ¡ndar (io, math, memory)
â”œâ”€â”€ tests/                     # Suites de pruebas unitarias en C99 / Unit tests
â”œâ”€â”€ tools/                     # Herramientas de sistemas y utilidades nativas
â”‚   â”œâ”€â”€ c2upl.c                # Transpilador nativo estricto C99 a UPL+ (0% Python)
â”‚   â”œâ”€â”€ upl_supervisor.c       # GuardiÃ¡n tÃ©cnico determinista / Antihallucination guard
â”‚   â””â”€â”€ ror_memory_guard.c     # Watchdog de memoria Win32
â”œâ”€â”€ upl.bat                    # Script lanzador del compilador (Windows)
â”œâ”€â”€ upl.sh                     # Script lanzador del compilador (Linux/POSIX)
â”œâ”€â”€ test.bat                   # Ejecutor de la suite completa de pruebas (Windows)
â””â”€â”€ test.sh                    # Ejecutor de la suite completa de pruebas (Linux/POSIX)
```

---

## ðŸ“œ Propiedad Intelectual y Licencia / Intellectual Property & License

Obra Protegida bajo registro legal de Propiedad Intelectual en **SafeCreative**.  
Protected work under legal Intellectual Property registration with **SafeCreative**.  
Open Core licensed under Apache 2.0. Proprietary engines distributed separately (see NOTICE.md).  
**Autor / Author:** JosÃ© Manuel Moreno (Noxferion)

---

> ðŸ’¬ **Contacto y Sugerencias / Contact & Feedback:**  
> Cualquier sugerencia podÃ©is mandarla por un mensaje privado.  
> *Any suggestion or feedback can be sent via private message.*

