#ifndef UPL_SEMA_H
#define UPL_SEMA_H

#include "upl_ast.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#define UPL_SEMA_MAX_SYMS  1024
#define UPL_SEMA_MAX_DIAGS 128

typedef enum {
    UPL_DIAG_WARNING = 1,
    UPL_DIAG_ERROR   = 2
} UplDiagSeverity;

typedef struct {
    UplDiagSeverity severity;
    size_t line;
    size_t column;
    char message[256];
} UplSemaDiag;

typedef struct {
    const char *name;
    int scope_depth;
    bool is_mut;
    bool is_fn;
    bool is_moved;
    size_t moved_line;
    const UplAstNode *type_node;
    size_t decl_line;
    size_t decl_col;
} UplSemaSym;

typedef struct {
    UplSemaSym syms[UPL_SEMA_MAX_SYMS];
    size_t sym_count;
    int scope_depth;

    UplSemaDiag diags[UPL_SEMA_MAX_DIAGS];
    size_t diag_count;
    size_t error_count;
    size_t warning_count;

    const char *source_file;
} UplSema;

void upl_sema_init(UplSema *sema, const char *source_file);
bool upl_sema_check(UplSema *sema, const UplAstNode *program);
void upl_sema_print_diags(const UplSema *sema, FILE *out);

#endif /* UPL_SEMA_H */
