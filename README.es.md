# UPL+ v2.4.0 — Lenguaje de Sistemas Determinista y Compilador C99

[English](README.md) | **Español**

**UPL+** es un lenguaje de programación de sistemas compilado y fuertemente tipado con un **compilador autónomo en ANSI C99**, sin recolector de basura, liberación determinista LIFO y auditoría estática integrada.

## Características Principales
- **Memoria Determinista sin GC:** Propiedad lineal (own/propio) con liberación garantizada mediante defer/posponer.
- **Auditoría Estática Integrada (uplc audit):** Verifica ciclos de vida de recursos, jerarquías de bloqueo e inmutabilidad al compilar.
- **Destinos C99 y WebAssembly:** Genera binarios nativos de 64 bits o módulos .wasm independientes (--target wasm32).
- **Aritmética Decimal Exacta (comp3):** Tipos BCD empaquetados sin errores de redondeo binarios.
- **Léxico Bilingüe:** Palabras clave nativas en español e inglés al mismo nivel de token.

## Inicio Rápido
`ash
./upl.sh --version
./bin/uplc audit examples/quickstart_30s.upl
./bin/uplc run examples/quickstart_30s.upl
`

## Licencia
Núcleo abierto y librería estándar bajo licencia **Apache 2.0**. Los motores comerciales se distribuyen por separado (ver NOTICE.md).
