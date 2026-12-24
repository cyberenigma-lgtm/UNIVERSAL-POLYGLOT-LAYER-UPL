#ifndef UPL_CODEGEN_H
#define UPL_CODEGEN_H

#include "upl_ast.h"
#include <stdio.h>
#include <stdbool.h>

/**
 * Generador de Código C99 (Backend Real) para UPL+
 * 
 * Transforma el Árbol de Sintaxis Abstracta (AST) validado
 * en código C99 estándar, portable y optimizable por GCC/Clang.
 */

typedef struct {
    FILE *out;
    int indent_level;
    bool had_error;
    char error_message[256];
    char pointer_vars[128][64];
    int pointer_var_count;
    const UplAstNode *defer_stack[64];
    int defer_count;
    const char *source_file;
    size_t last_emitted_line;
    bool emit_line_directives;
    bool anti_debug;
} UplCodeGen;

/* Inicializar el generador con un flujo de salida */
void upl_codegen_init(UplCodeGen *gen, FILE *out);

/* Asociar archivo fuente .upl para emitir directivas #line (depuracion real GDB/LLDB) */
void upl_codegen_set_source(UplCodeGen *gen, const char *filename);

/* Emitir código C99 completo a partir de un nodo AST_PROGRAM */
bool upl_codegen_generate(UplCodeGen *gen, const UplAstNode *program);

/* Emitir cabecera publica C/C++ (.h) para interoperabilidad bidireccional */
bool upl_codegen_emit_header(const UplAstNode *program, FILE *out, const char *guard_name);

#endif /* UPL_CODEGEN_H */
