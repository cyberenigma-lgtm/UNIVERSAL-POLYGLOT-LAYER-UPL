# Architectural & Licensing Transition Report — UPL+ v2.4.0 (Open Core Edition)

**Date:** December 3, 2026  
**Author:** José Manuel Moreno (Noxferion)  
**Scope:** Repository Restructuring, License Standardization (Apache 2.0), and Release History Consolidation  

---

## 🇪🇸 Resumen Ejecutivo (Español)

A partir de la versión **v2.4.0**, el proyecto **UPL+ (Universal Polyglot Layer Plus)** adopta formalmente una **arquitectura Open Core** con el objetivo de facilitar su adopción como lenguaje de programación de sistemas estándar en entornos empresariales, académicos y de código abierto.

### Motivos de la Consolidación de Releases e Historial (v2.0.0 – v2.3.0 -> v2.4.0)

1. **Separación de Propiedad Intelectual (Núcleo Abierto vs. Motores Comerciales):**
   - Las primeras versiones (v2.0.0 a v2.3.0) combinaban en un mismo árbol de código fuente tanto el compilador base (`uplc`), la librería estándar (`modules/std/`) y las herramientas de auditoría (`uplc audit`), como motores propietarios especializados (`DVTRGAS-30`, `NeuroCOBOL`, `GXNOX`, `IAGROK`, `NUASM`) registrados bajo protección legal en **SafeCreative**.
   - Para evitar conflictos legales de licenciamiento y garantizar que ningún componente propietario quedara expuesto en instantáneas históricas o archivos fuente empaquetados automáticamente (`Source code zip/tar.gz`), se extrajeron los motores comerciales a un repositorio privado independiente (`UPL-Enterprise-Engines`) y se consolidó una línea base limpia desde **v2.4.0**.

2. **Estandarización bajo Licencia Apache 2.0:**
   - El compilador nativo C99 (`uplc`), el transpilador (`c2upl`), el motor matemático decimal (`COMP-3 BCD`), el auditor estático (`uplc audit`) y la librería estándar abierta se publican íntegramente bajo **Apache License 2.0**, eliminando ambigüedades legales y permitiendo su uso libre en proyectos comerciales y *open source*.

3. **Certificación de Integridad (0 Dependencias Privadas):**
   - El núcleo público v2.4.0 es 100% autónomo, compila sin dependencias externas y supera las **8/8 suites de verificación integral** y la certificación criptográfica **SHA-256** (`upl_pm verify`).

---

## 🇬🇧 Executive Summary (English)

Starting with **v2.4.0**, **UPL+ (Universal Polyglot Layer Plus)** formally adopts an **Open Core architecture** to enable frictionless adoption as a standard systems programming language across enterprise, academic, and open-source environments.

### Rationale for Release & History Consolidation (v2.0.0 – v2.3.0 -> v2.4.0)

1. **Intellectual Property Separation (Open Core vs. Commercial Engines):**
   - Early releases (v2.0.0 through v2.3.0) bundled the core C99 compiler (`uplc`), standard library (`modules/std/`), and static auditing tools (`uplc audit`) alongside proprietary domain engines (`DVTRGAS-30`, `NeuroCOBOL`, `GXNOX`, `IAGROK`, `NUASM`) protected under **SafeCreative** IP registration.
   - To prevent licensing ambiguities and ensure proprietary source files were not distributed via automated historical release archives (`Source code zip/tar.gz`), all commercial engines were extracted into a separate private repository (`UPL-Enterprise-Engines`), establishing a clean, self-contained baseline at **v2.4.0**.

2. **Apache License 2.0 Standardization:**
   - The standalone C99 compiler (`uplc`), C99-to-UPL+ transpiler (`c2upl`), `COMP-3 BCD` decimal engine, static resource auditor (`uplc audit`), and open standard library are now licensed under **Apache License 2.0**.

3. **Verified Self-Contained Toolchain:**
   - The v2.4.0 Open Core release builds with zero proprietary dependencies and passes **8/8 verification suites** alongside **SHA-256 module certification** (`upl_pm verify`).