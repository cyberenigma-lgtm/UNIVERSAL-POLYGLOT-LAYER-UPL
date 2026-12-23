#include "upl_sema.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

static void sema_diag(UplSema *s, UplDiagSeverity sev, size_t line, size_t col, const char *fmt, ...) {
    if (!s || s->diag_count >= UPL_SEMA_MAX_DIAGS) return;
    UplSemaDiag *d = &s->diags[s->diag_count++];
    d->severity = sev;
    d->line = line;
    d->column = col;
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(d->message, sizeof(d->message), fmt, ap);
    va_end(ap);
    if (sev == UPL_DIAG_ERROR) s->error_count++;
    else s->warning_count++;
}

static void sema_push_scope(UplSema *s) {
    s->scope_depth++;
}

static void sema_pop_scope(UplSema *s) {
    while (s->sym_count > 0 && s->syms[s->sym_count - 1].scope_depth == s->scope_depth) {
        s->sym_count--;
    }
    if (s->scope_depth > 0) s->scope_depth--;
}

static UplSemaSym *sema_lookup_local(UplSema *s, const char *name) {
    if (!name) return NULL;
    for (size_t i = s->sym_count; i > 0; --i) {
        UplSemaSym *sym = &s->syms[i - 1];
        if (sym->scope_depth < s->scope_depth) break;
        if (sym->name && strcmp(sym->name, name) == 0) return sym;
    }
    return NULL;
}

static UplSemaSym *sema_lookup(UplSema *s, const char *name) {
    if (!name) return NULL;
    for (size_t i = s->sym_count; i > 0; --i) {
        UplSemaSym *sym = &s->syms[i - 1];
        if (sym->name && strcmp(sym->name, name) == 0) return sym;
    }
    return NULL;
}

static void sema_declare(UplSema *s, const char *name, bool is_mut, bool is_fn,
                         const UplAstNode *type_node, size_t line, size_t col) {
    if (!name || s->sym_count >= UPL_SEMA_MAX_SYMS) return;
    UplSemaSym *existing = sema_lookup_local(s, name);
    if (existing) {
        sema_diag(s, UPL_DIAG_WARNING, line, col,
                  "redeclaracion de '%s' en el mismo ambito (previa en linea %zu)",
                  name, existing->decl_line);
        return;
    }
    UplSemaSym *sym = &s->syms[s->sym_count++];
    sym->name = name;
    sym->scope_depth = s->scope_depth;
    sym->is_mut = is_mut;
    sym->is_fn = is_fn;
    sym->is_moved = false;
    sym->moved_line = 0;
    sym->type_node = type_node;
    sym->decl_line = line;
    sym->decl_col = col;
}

static bool is_str_type(const UplAstNode *t) {
    return t && t->kind == AST_TYPE_PRIMITIVE && t->as.type_spec.prim == UPL_TYPE_STR;
}

static bool is_int_type(const UplAstNode *t) {
    if (!t || t->kind != AST_TYPE_PRIMITIVE) return false;
    UplPrimitiveType p = t->as.type_spec.prim;
    return (p == UPL_TYPE_I8 || p == UPL_TYPE_I16 || p == UPL_TYPE_I32 || p == UPL_TYPE_I64 ||
            p == UPL_TYPE_U8 || p == UPL_TYPE_U16 || p == UPL_TYPE_U32 || p == UPL_TYPE_U64 ||
            p == UPL_TYPE_USIZE);
}

static void sema_check_expr(UplSema *s, const UplAstNode *node);
static void sema_check_stmt(UplSema *s, const UplAstNode *node);

static void sema_check_type_init(UplSema *s, const UplAstNode *type_node,
                                 const UplAstNode *init_expr, const char *name,
                                 size_t line, size_t col) {
    if (!type_node || !init_expr) return;
    if (is_int_type(type_node) && init_expr->kind == AST_LITERAL_STRING) {
        sema_diag(s, UPL_DIAG_ERROR, line, col,
                  "incompatibilidad de tipo en '%s': se esperaba entero pero se asigno cadena", name);
    } else if (is_str_type(type_node) &&
               (init_expr->kind == AST_LITERAL_INT || init_expr->kind == AST_LITERAL_FLOAT)) {
        sema_diag(s, UPL_DIAG_ERROR, line, col,
                  "incompatibilidad de tipo en '%s': se esperaba cadena pero se asigno numero", name);
    } else if (type_node->kind == AST_TYPE_PRIMITIVE &&
               type_node->as.type_spec.prim == UPL_TYPE_BOOL &&
               init_expr->kind == AST_LITERAL_STRING) {
        sema_diag(s, UPL_DIAG_ERROR, line, col,
                  "incompatibilidad de tipo en '%s': se esperaba bool pero se asigno cadena", name);
    }
}

static void sema_check_expr(UplSema *s, const UplAstNode *node) {
    if (!node) return;
    switch (node->kind) {
        case AST_IDENTIFIER: {
            UplSemaSym *sym = sema_lookup(s, node->as.ident.name);
            if (sym && !sym->is_fn && sym->is_moved) {
                sema_diag(s, UPL_DIAG_ERROR, node->line, node->column,
                          "uso de variable movida '%s' (transferida en linea %zu)",
                          node->as.ident.name, sym->moved_line);
            }
            break;
        }
        case AST_EXPR_ASSIGN:
        case AST_EXPR_BINARY: {
            TokenType op = node->as.binary_expr.op;
            bool is_assign = (node->kind == AST_EXPR_ASSIGN ||
                              op == TOKEN_OP_ASSIGN || op == TOKEN_OP_ADD_ASSIGN ||
                              op == TOKEN_OP_SUB_ASSIGN || op == TOKEN_OP_MUL_ASSIGN ||
                              op == TOKEN_OP_DIV_ASSIGN || op == TOKEN_OP_MOD_ASSIGN ||
                              op == TOKEN_OP_AND_ASSIGN || op == TOKEN_OP_OR_ASSIGN ||
                              op == TOKEN_OP_XOR_ASSIGN || op == TOKEN_OP_SHL_ASSIGN ||
                              op == TOKEN_OP_SHR_ASSIGN);
            if (is_assign && node->as.binary_expr.left &&
                node->as.binary_expr.left->kind == AST_IDENTIFIER) {
                const char *nm = node->as.binary_expr.left->as.ident.name;
                UplSemaSym *sym = sema_lookup(s, nm);
                if (sym && !sym->is_fn && !sym->is_mut) {
                    sema_diag(s, UPL_DIAG_ERROR, node->line, node->column,
                              "asignacion a variable inmutable '%s' (declarada en linea %zu)",
                              nm, sym->decl_line);
                }
                if (sym && sym->type_node) {
                    sema_check_type_init(s, sym->type_node, node->as.binary_expr.right,
                                         nm, node->line, node->column);
                }
                sema_check_expr(s, node->as.binary_expr.right);
                /* Si es asignacion simple (=) a variable mutable, queda reinicializada */
                if (sym && !sym->is_fn && sym->is_mut &&
                    (node->kind == AST_EXPR_ASSIGN || op == TOKEN_OP_ASSIGN)) {
                    sym->is_moved = false;
                    sym->moved_line = 0;
                }
                break;
            }
            sema_check_expr(s, node->as.binary_expr.left);
            sema_check_expr(s, node->as.binary_expr.right);
            break;
        }
        case AST_EXPR_UNARY:
            sema_check_expr(s, node->as.unary_expr.operand);
            break;
        case AST_EXPR_CALL: {
            bool is_move_call = false;
            if (node->as.call_expr.callee &&
                node->as.call_expr.callee->kind == AST_IDENTIFIER &&
                node->as.call_expr.callee->as.ident.name) {
                const char *cname = node->as.call_expr.callee->as.ident.name;
                if (strcmp(cname, "move") == 0 || strcmp(cname, "mover") == 0) {
                    is_move_call = true;
                }
            }
            if (!is_move_call) {
                sema_check_expr(s, node->as.call_expr.callee);
            }
            for (UplAstList *a = node->as.call_expr.args; a != NULL; a = a->next) {
                sema_check_expr(s, a->node);
                if (is_move_call && a->node && a->node->kind == AST_IDENTIFIER) {
                    UplSemaSym *sym = sema_lookup(s, a->node->as.ident.name);
                    if (sym && !sym->is_fn) {
                        sym->is_moved = true;
                        sym->moved_line = node->line;
                    }
                }
            }
            break;
        }
        case AST_EXPR_MEMBER:
            sema_check_expr(s, node->as.member_expr.object);
            break;
        case AST_EXPR_INDEX:
            sema_check_expr(s, node->as.index_expr.array);
            sema_check_expr(s, node->as.index_expr.index);
            break;
        case AST_EXPR_CAST:
            sema_check_expr(s, node->as.cast_expr.expr);
            break;
        default:
            break;
    }
}

static void sema_check_block(UplSema *s, const UplAstNode *block) {
    if (!block || block->kind != AST_STMT_BLOCK) return;
    sema_push_scope(s);
    for (UplAstList *l = block->as.block.stmts; l != NULL; l = l->next) {
        sema_check_stmt(s, l->node);
    }
    sema_pop_scope(s);
}

static void sema_check_stmt(UplSema *s, const UplAstNode *node) {
    if (!node) return;
    switch (node->kind) {
        case AST_STMT_LET:
            sema_check_expr(s, node->as.stmt_let.init_expr);
            sema_check_type_init(s, node->as.stmt_let.type, node->as.stmt_let.init_expr,
                                 node->as.stmt_let.name, node->line, node->column);
            sema_declare(s, node->as.stmt_let.name, node->as.stmt_let.is_mut,
                         false, node->as.stmt_let.type, node->line, node->column);
            break;
        case AST_STMT_IF:
            sema_check_expr(s, node->as.stmt_if.cond);
            sema_check_stmt(s, node->as.stmt_if.then_block);
            sema_check_stmt(s, node->as.stmt_if.else_branch);
            break;
        case AST_STMT_WHILE:
            sema_check_expr(s, node->as.stmt_while.cond);
            sema_check_stmt(s, node->as.stmt_while.body);
            break;
        case AST_STMT_FOR:
            sema_push_scope(s);
            sema_check_stmt(s, node->as.stmt_for.init);
            sema_check_expr(s, node->as.stmt_for.cond);
            sema_check_expr(s, node->as.stmt_for.step);
            sema_check_stmt(s, node->as.stmt_for.body);
            sema_pop_scope(s);
            break;
        case AST_STMT_RETURN:
            sema_check_expr(s, node->as.stmt_return.expr);
            break;
        case AST_STMT_DEFER:
            sema_check_stmt(s, node->as.stmt_defer.stmt);
            break;
        case AST_STMT_MATCH:
            sema_check_expr(s, node->as.stmt_match.expr);
            for (UplAstList *c = node->as.stmt_match.cases; c != NULL; c = c->next) {
                if (c->node && c->node->kind == AST_MATCH_CASE) {
                    sema_check_stmt(s, c->node->as.match_case.body);
                }
            }
            break;
        case AST_STMT_BLOCK:
            sema_check_block(s, node);
            break;
        case AST_STMT_EXPR:
            sema_check_expr(s, node->as.unary_expr.operand);
            break;
        default:
            break;
    }
}

void upl_sema_init(UplSema *sema, const char *source_file) {
    memset(sema, 0, sizeof(*sema));
    sema->source_file = source_file;
}

bool upl_sema_check(UplSema *sema, const UplAstNode *program) {
    if (!sema || !program || program->kind != AST_PROGRAM) return false;

    /* Pasada 1: registrar declaraciones de funciones en ambito global */
    for (UplAstList *l = program->as.program.items; l != NULL; l = l->next) {
        if (l->node && l->node->kind == AST_DECL_FN) {
            sema_declare(sema, l->node->as.decl_fn.name, false, true,
                         l->node->as.decl_fn.return_type, l->node->line, l->node->column);
        }
    }

    /* Pasada 2: comprobar cuerpos de funciones y sentencias globales */
    for (UplAstList *l = program->as.program.items; l != NULL; l = l->next) {
        if (!l->node) continue;
        if (l->node->kind == AST_DECL_FN) {
            sema_push_scope(sema);
            for (UplAstList *p = l->node->as.decl_fn.params; p != NULL; p = p->next) {
                if (p->node && p->node->kind == AST_DECL_PARAM) {
                    sema_declare(sema, p->node->as.decl_param.name, true, false,
                                 p->node->as.decl_param.type, p->node->line, p->node->column);
                }
            }
            sema_check_block(sema, l->node->as.decl_fn.body);
            sema_pop_scope(sema);
        } else if (l->node->kind == AST_STMT_LET) {
            sema_check_stmt(sema, l->node);
        }
    }

    return (sema->error_count == 0);
}

void upl_sema_print_diags(const UplSema *sema, FILE *out) {
    if (!sema || !out) return;
    const char *file = sema->source_file ? sema->source_file : "<input>";
    for (size_t i = 0; i < sema->diag_count; ++i) {
        const UplSemaDiag *d = &sema->diags[i];
        fprintf(out, "%s:%zu:%zu: %s: %s\n",
                file, d->line, d->column,
                (d->severity == UPL_DIAG_ERROR) ? "error" : "warning",
                d->message);
    }
}
