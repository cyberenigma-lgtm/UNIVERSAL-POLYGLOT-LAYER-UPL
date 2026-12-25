/*
 * UPL+ WebAssembly Entrypoint (Emscripten / C99)
 *
 * Compila directamente el frontend y backend C99 real de UPL+
 * (lexer -> parser -> upl_sema -> upl_codegen) en el navegador,
 * sin invocar procesos externos ni system().
 *
 * Build:
 *   emcc -O2 tools/upl_wasm.c compiler/upl_arena.c compiler/lexer.c \
 *     compiler/upl_ast.c compiler/upl_parser.c compiler/upl_sema.c \
 *     compiler/upl_codegen.c -I compiler -s WASM=1 -s MODULARIZE=1 \
 *     -s EXPORT_ES6=1 \
 *     -s EXPORTED_FUNCTIONS="['_wasm_check_and_emit_c','_wasm_check_and_emit_json','_wasm_audit','_malloc','_free']" \
 *     -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap','UTF8ToString']" \
 *     -s ALLOW_MEMORY_GROWTH=1 -o docs/playground/upl_core.js
 */

#include "upl_arena.h"
#include "lexer.h"
#include "upl_ast.h"
#include "upl_parser.h"
#include "upl_sema.h"
#include "upl_codegen.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#define UPL_WASM_EXPORT EMSCRIPTEN_KEEPALIVE
#else
#define UPL_WASM_EXPORT
#endif

static char g_wasm_out[131072];
static char g_wasm_json[262144];

static void json_buf_append_raw(char *dst, size_t cap, size_t *pos, const char *s) {
    if (!dst || !pos || !s) return;
    while (*s && *pos + 1 < cap) {
        dst[(*pos)++] = *s++;
    }
    dst[*pos] = '\0';
}

static void json_buf_append_escaped(char *dst, size_t cap, size_t *pos, const char *s) {
    if (!dst || !pos || !s) return;
    static const char hex[] = "0123456789abcdef";
    while (*s) {
        unsigned char c = (unsigned char)*s++;
        if (c == '"' || c == '\\') {
            if (*pos + 2 >= cap) break;
            dst[(*pos)++] = '\\';
            dst[(*pos)++] = (char)c;
        } else if (c == '\n') {
            if (*pos + 2 >= cap) break;
            dst[(*pos)++] = '\\';
            dst[(*pos)++] = 'n';
        } else if (c == '\r') {
            if (*pos + 2 >= cap) break;
            dst[(*pos)++] = '\\';
            dst[(*pos)++] = 'r';
        } else if (c == '\t') {
            if (*pos + 2 >= cap) break;
            dst[(*pos)++] = '\\';
            dst[(*pos)++] = 't';
        } else if (c < 0x20) {
            if (*pos + 6 >= cap) break;
            dst[(*pos)++] = '\\';
            dst[(*pos)++] = 'u';
            dst[(*pos)++] = '0';
            dst[(*pos)++] = '0';
            dst[(*pos)++] = hex[(c >> 4) & 0x0F];
            dst[(*pos)++] = hex[c & 0x0F];
        } else {
            if (*pos + 1 >= cap) break;
            dst[(*pos)++] = (char)c;
        }
    }
    dst[*pos] = '\0';
}

static void json_buf_append_diag(char *dst, size_t cap, size_t *pos, int *first,
                                 size_t line, size_t col, int severity, const char *msg) {
    if (!dst || !pos || !first) return;
    size_t ln = (line > 0) ? line : 1;
    size_t cl = (col > 0) ? col : 1;
    char head[160];
    int nw = snprintf(head, sizeof(head),
                      "%s{\"line\":%zu,\"col\":%zu,\"endLine\":%zu,\"endCol\":%zu,\"severity\":%d,\"message\":\"",
                      *first ? "" : ",", ln, cl, ln, cl + 1, severity);
    if (nw > 0 && *pos + (size_t)nw + 8 < cap) {
        json_buf_append_raw(dst, cap, pos, head);
        json_buf_append_escaped(dst, cap, pos, msg ? msg : "");
        json_buf_append_raw(dst, cap, pos, "\"}");
        *first = 0;
    }
}

static char *read_file_to_static(FILE *fp, size_t max_bytes) {
    if (!fp) return "";
    fflush(fp);
    fseek(fp, 0, SEEK_END);
    long sz = ftell(fp);
    if (sz < 0) sz = 0;
    if ((size_t)sz >= max_bytes) sz = (long)(max_bytes - 1);
    fseek(fp, 0, SEEK_SET);
    size_t rd = fread(g_wasm_out, 1, (size_t)sz, fp);
    g_wasm_out[rd] = '\0';
    return g_wasm_out;
}

UPL_WASM_EXPORT
const char *wasm_check_and_emit_c(const char *upl_src, int anti_debug) {
    if (!upl_src) {
        snprintf(g_wasm_out, sizeof(g_wasm_out), "ERROR: empty input\n");
        return g_wasm_out;
    }

    UPL_Arena arena;
    upl_arena_init(&arena, 131072);

    Lexer lex;
    lexer_init(&lex, upl_src);

    UplParser parser;
    upl_parser_init(&parser, &lex, &arena);

    UplAstNode *prog = upl_parser_parse_program(&parser);
    if (parser.had_error || !prog) {
        snprintf(g_wasm_out, sizeof(g_wasm_out), "[PARSE ERROR]\n%s\n", parser.error_message);
        upl_parser_free(&parser);
        upl_arena_free(&arena);
        return g_wasm_out;
    }

    UplSema sema;
    upl_sema_init(&sema, "playground.upl");
    upl_sema_check(&sema, prog);
    if (sema.error_count > 0) {
        size_t pos = (size_t)snprintf(g_wasm_out, sizeof(g_wasm_out),
                                      "[SEMA ERROR] %zu error(s), %zu warning(s)\n",
                                      sema.error_count, sema.warning_count);
        for (size_t i = 0; i < sema.diag_count && pos + 280 < sizeof(g_wasm_out); ++i) {
            const UplSemaDiag *d = &sema.diags[i];
            pos += (size_t)snprintf(g_wasm_out + pos, sizeof(g_wasm_out) - pos,
                                    "playground.upl:%zu:%zu: %s: %s\n",
                                    d->line, d->column,
                                    (d->severity == UPL_DIAG_ERROR) ? "error" : "warning",
                                    d->message);
        }
        upl_parser_free(&parser);
        upl_arena_free(&arena);
        return g_wasm_out;
    }

    FILE *tmp = tmpfile();
    if (!tmp) {
        snprintf(g_wasm_out, sizeof(g_wasm_out), "[INTERNAL ERROR] tmpfile() failed\n");
        upl_parser_free(&parser);
        upl_arena_free(&arena);
        return g_wasm_out;
    }

    UplCodeGen cg;
    upl_codegen_init(&cg, tmp);
    cg.anti_debug = (anti_debug != 0);
    upl_codegen_set_source(&cg, anti_debug ? NULL : "playground.upl");
    upl_codegen_generate(&cg, prog);

    read_file_to_static(tmp, sizeof(g_wasm_out));
    fclose(tmp);
    upl_parser_free(&parser);
    upl_arena_free(&arena);
    return g_wasm_out;
}

/*
 * Contrato JSON blindado (compatible con upl_lsp):
 * {"ok":true|false,"c_code":"...","diagnostics":[{"line":1,"col":5,"endLine":1,"endCol":6,"severity":1,"message":"..."}]}
 * Coordenadas en base 1; endLine = line, endCol = col + 1; severity = 1 (error) | 2 (warning).
 */
UPL_WASM_EXPORT
const char *wasm_check_and_emit_json(const char *upl_src, int anti_debug) {
    size_t pos = 0;
    g_wasm_json[0] = '\0';

    if (!upl_src) {
        int first = 1;
        json_buf_append_raw(g_wasm_json, sizeof(g_wasm_json), &pos, "{\"ok\":false,\"c_code\":\"\",\"diagnostics\":[");
        json_buf_append_diag(g_wasm_json, sizeof(g_wasm_json), &pos, &first, 1, 1, 1, "Empty input");
        json_buf_append_raw(g_wasm_json, sizeof(g_wasm_json), &pos, "]}");
        return g_wasm_json;
    }

    UPL_Arena arena;
    upl_arena_init(&arena, 131072);

    Lexer lex;
    lexer_init(&lex, upl_src);

    UplParser parser;
    upl_parser_init(&parser, &lex, &arena);

    UplAstNode *prog = upl_parser_parse_program(&parser);
    if (parser.had_error || !prog) {
        int first = 1;
        json_buf_append_raw(g_wasm_json, sizeof(g_wasm_json), &pos, "{\"ok\":false,\"c_code\":\"\",\"diagnostics\":[");
        json_buf_append_diag(g_wasm_json, sizeof(g_wasm_json), &pos, &first,
                             parser.error_line, parser.error_column, 1,
                             parser.error_message[0] ? parser.error_message : "Syntax error");
        json_buf_append_raw(g_wasm_json, sizeof(g_wasm_json), &pos, "]}");
        upl_parser_free(&parser);
        upl_arena_free(&arena);
        return g_wasm_json;
    }

    UplSema sema;
    upl_sema_init(&sema, "playground.upl");
    upl_sema_check(&sema, prog);
    if (sema.error_count > 0) {
        int first = 1;
        json_buf_append_raw(g_wasm_json, sizeof(g_wasm_json), &pos, "{\"ok\":false,\"c_code\":\"\",\"diagnostics\":[");
        for (size_t i = 0; i < sema.diag_count && pos + 64 < sizeof(g_wasm_json); ++i) {
            const UplSemaDiag *d = &sema.diags[i];
            int sev = (d->severity == UPL_DIAG_ERROR) ? 1 : 2;
            json_buf_append_diag(g_wasm_json, sizeof(g_wasm_json), &pos, &first,
                                 d->line, d->column, sev, d->message);
        }
        json_buf_append_raw(g_wasm_json, sizeof(g_wasm_json), &pos, "]}");
        upl_parser_free(&parser);
        upl_arena_free(&arena);
        return g_wasm_json;
    }

    FILE *tmp = tmpfile();
    if (!tmp) {
        int first = 1;
        json_buf_append_raw(g_wasm_json, sizeof(g_wasm_json), &pos, "{\"ok\":false,\"c_code\":\"\",\"diagnostics\":[");
        json_buf_append_diag(g_wasm_json, sizeof(g_wasm_json), &pos, &first, 1, 1, 1, "tmpfile() failed");
        json_buf_append_raw(g_wasm_json, sizeof(g_wasm_json), &pos, "]}");
        upl_parser_free(&parser);
        upl_arena_free(&arena);
        return g_wasm_json;
    }

    UplCodeGen cg;
    upl_codegen_init(&cg, tmp);
    cg.anti_debug = (anti_debug != 0);
    upl_codegen_set_source(&cg, anti_debug ? NULL : "playground.upl");
    upl_codegen_generate(&cg, prog);

    read_file_to_static(tmp, sizeof(g_wasm_out));
    fclose(tmp);

    json_buf_append_raw(g_wasm_json, sizeof(g_wasm_json), &pos, "{\"ok\":true,\"c_code\":\"");
    json_buf_append_escaped(g_wasm_json, sizeof(g_wasm_json), &pos, g_wasm_out);
    json_buf_append_raw(g_wasm_json, sizeof(g_wasm_json), &pos, "\",\"diagnostics\":[");
    int first = 1;
    for (size_t i = 0; i < sema.diag_count && pos + 64 < sizeof(g_wasm_json); ++i) {
        const UplSemaDiag *d = &sema.diags[i];
        int sev = (d->severity == UPL_DIAG_ERROR) ? 1 : 2;
        json_buf_append_diag(g_wasm_json, sizeof(g_wasm_json), &pos, &first,
                             d->line, d->column, sev, d->message);
    }
    json_buf_append_raw(g_wasm_json, sizeof(g_wasm_json), &pos, "]}");

    upl_parser_free(&parser);
    upl_arena_free(&arena);
    return g_wasm_json;
}

static int count_substr_w(const char *hay, const char *needle) {
    if (!hay || !needle || !needle[0]) return 0;
    int c = 0;
    size_t nlen = strlen(needle);
    const char *p = hay;
    while ((p = strstr(p, needle)) != NULL) {
        c++;
        p += nlen;
    }
    return c;
}

UPL_WASM_EXPORT
const char *wasm_audit(const char *upl_src) {
    if (!upl_src) return "ERROR: empty input\n";
    int n_defer = count_substr_w(upl_src, "defer ") + count_substr_w(upl_src, "posponer ") + count_substr_w(upl_src, "diferir ");
    int n_own = count_substr_w(upl_src, "own ") + count_substr_w(upl_src, "propio ");
    int n_move = count_substr_w(upl_src, "move(") + count_substr_w(upl_src, "mover(");
    int n_comp3 = count_substr_w(upl_src, "comp3");
    int n_lock = count_substr_w(upl_src, "lock_rank") + count_substr_w(upl_src, "rango_bloqueo");
    int n_embed = count_substr_w(upl_src, "embed ") + count_substr_w(upl_src, "incrustar ");

    snprintf(g_wasm_out, sizeof(g_wasm_out),
             "=== UPL+ WASM AUDIT ===\n"
             "  defer/posponer : %d\n"
             "  own/propio     : %d\n"
             "  move/mover     : %d\n"
             "  comp3 BCD      : %d\n"
             "  lock_rank      : %d\n"
             "  embed C blocks : %d\n"
             "  Status         : %s\n",
             n_defer, n_own, n_move, n_comp3, n_lock, n_embed,
             (n_own > n_defer) ? "WARNING (own > defer)" : "PASS");
    return g_wasm_out;
}

