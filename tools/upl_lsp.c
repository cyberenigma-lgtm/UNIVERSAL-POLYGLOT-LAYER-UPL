/*
 * upl_lsp.c — Servidor LSP minimo (JSON-RPC 2.0 sobre stdin/stdout) para UPL+
 * Reutiliza lexer.c, upl_parser.c y upl_sema.c para emitir diagnosticos en vivo
 * (textDocument/publishDiagnostics) en VS Code / Antigravity / Neovim.
 */
#include "lexer.h"
#include "upl_parser.h"
#include "upl_sema.h"
#include "upl_arena.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif

static void lsp_send(const char *json) {
    size_t len = strlen(json);
    fprintf(stdout, "Content-Length: %zu\r\n\r\n%s", len, json);
    fflush(stdout);
}

#define UPL_LSP_MAX_MSG (4 * 1024 * 1024)

static char *lsp_read_msg(void) {
    char line[512];
    size_t content_len = 0;
    while (fgets(line, sizeof(line), stdin)) {
        if (strcmp(line, "\r\n") == 0 || strcmp(line, "\n") == 0) break;
        if (strncmp(line, "Content-Length:", 15) == 0) {
            unsigned long long parsed = strtoull(line + 15, NULL, 10);
            if (parsed == 0 || parsed > UPL_LSP_MAX_MSG) return NULL;
            content_len = (size_t)parsed;
        }
    }
    if (content_len == 0) return NULL;
    char *buf = (char *)malloc(content_len + 1);
    if (!buf) return NULL;
    size_t total = 0;
    while (total < content_len) {
        size_t got = fread(buf + total, 1, content_len - total, stdin);
        if (got == 0) break;
        total += got;
    }
    if (total != content_len) {
        free(buf);
        return NULL;
    }
    buf[total] = '\0';
    return buf;
}

static bool json_get_int(const char *json, const char *key, int *out) {
    const char *p = strstr(json, key);
    if (!p) return false;
    p += strlen(key);
    while (*p == ' ' || *p == '\t' || *p == ':') p++;
    *out = atoi(p);
    return true;
}

static bool json_get_str(const char *json, const char *key, char *out, size_t max) {
    const char *p = strstr(json, key);
    if (!p) return false;
    p += strlen(key);
    while (*p && *p != '"') p++;
    if (*p != '"') return false;
    p++;
    size_t i = 0;
    while (*p && *p != '"' && i < max - 1) {
        if (*p == '\\' && p[1]) {
            p++;
            if (*p == 'n') out[i++] = '\n';
            else if (*p == 'r') out[i++] = '\r';
            else if (*p == 't') out[i++] = '\t';
            else out[i++] = *p;
            p++;
        } else {
            out[i++] = *p++;
        }
    }
    out[i] = '\0';
    return true;
}

static void json_escape(const char *src, char *dst, size_t max) {
    size_t i = 0;
    while (*src && i + 2 < max) {
        if (*src == '"' || *src == '\\') { dst[i++] = '\\'; dst[i++] = *src++; }
        else if (*src == '\n') { dst[i++] = '\\'; dst[i++] = 'n'; src++; }
        else if (*src == '\r') { src++; }
        else dst[i++] = *src++;
    }
    dst[i] = '\0';
}

static void publish_diags(const char *uri, const char *text) {
    UPL_Arena arena;
    upl_arena_init(&arena, 256 * 1024);

    Lexer lex;
    lexer_init(&lex, text);
    UplParser parser;
    upl_parser_init(&parser, &lex, &arena);
    UplAstNode *prog = upl_parser_parse_program(&parser);

    char out[16384];
    size_t off = 0;
    char esc_uri[1024];
    json_escape(uri, esc_uri, sizeof(esc_uri));
    int nw = snprintf(out + off, sizeof(out) - off,
        "{\"jsonrpc\":\"2.0\",\"method\":\"textDocument/publishDiagnostics\",\"params\":{\"uri\":\"%s\",\"diagnostics\":[",
        esc_uri);
    if (nw > 0 && (size_t)nw < sizeof(out) - off) off += (size_t)nw;

    bool first = true;
    if (parser.had_error && off + 512 < sizeof(out)) {
        char em[512];
        json_escape(parser.error_message, em, sizeof(em));
        size_t ln = parser.error_line > 0 ? parser.error_line - 1 : 0;
        size_t cl = parser.error_column > 0 ? parser.error_column - 1 : 0;
        nw = snprintf(out + off, sizeof(out) - off,
            "{\"range\":{\"start\":{\"line\":%zu,\"character\":%zu},\"end\":{\"line\":%zu,\"character\":%zu}},"
            "\"severity\":1,\"source\":\"uplc-parser\",\"message\":\"%s\"}",
            ln, cl, ln, cl + 1, em);
        if (nw > 0 && (size_t)nw < sizeof(out) - off) off += (size_t)nw;
        first = false;
    }

    if (prog) {
        UplSema sema;
        upl_sema_init(&sema, uri);
        upl_sema_check(&sema, prog);
        for (size_t i = 0; i < sema.diag_count && off + 512 < sizeof(out); ++i) {
            const UplSemaDiag *d = &sema.diags[i];
            char em[512];
            json_escape(d->message, em, sizeof(em));
            size_t ln = d->line > 0 ? d->line - 1 : 0;
            size_t cl = d->column > 0 ? d->column - 1 : 0;
            int sev = (d->severity == UPL_DIAG_ERROR) ? 1 : 2;
            nw = snprintf(out + off, sizeof(out) - off,
                "%s{\"range\":{\"start\":{\"line\":%zu,\"character\":%zu},\"end\":{\"line\":%zu,\"character\":%zu}},"
                "\"severity\":%d,\"source\":\"uplc-sema\",\"message\":\"%s\"}",
                first ? "" : ",", ln, cl, ln, cl + 1, sev, em);
            if (nw > 0 && (size_t)nw < sizeof(out) - off) off += (size_t)nw;
            first = false;
        }
    }

    if (off + 4 < sizeof(out)) {
        snprintf(out + off, sizeof(out) - off, "]}}");
    } else {
        strcpy(out + sizeof(out) - 4, "]}}");
    }
    lsp_send(out);
    upl_arena_free(&arena);
}

static bool json_has_method(const char *json, const char *method) {
    const char *p = json;
    size_t mlen = strlen(method);
    while ((p = strstr(p, "\"method\"")) != NULL) {
        p += 8;
        while (*p == ' ' || *p == '\t' || *p == ':') p++;
        if (*p == '"' && strncmp(p + 1, method, mlen) == 0 && p[1 + mlen] == '"') {
            return true;
        }
    }
    return false;
}

int main(void) {
#ifdef _WIN32
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
#endif
    for (;;) {
        char *msg = lsp_read_msg();
        if (!msg) break;
        if (json_has_method(msg, "initialize")) {
            int id = 1;
            json_get_int(msg, "\"id\"", &id);
            char resp[512];
            snprintf(resp, sizeof(resp),
                "{\"jsonrpc\":\"2.0\",\"id\":%d,\"result\":{\"capabilities\":{"
                "\"textDocumentSync\":1,"
                "\"completionProvider\":{\"triggerCharacters\":[\".\",\"/\"]},"
                "\"hoverProvider\":true},"
                "\"serverInfo\":{\"name\":\"upl_lsp\",\"version\":\"3.0.0\"}}}", id);
            lsp_send(resp);
        } else if (json_has_method(msg, "textDocument/completion")) {
            int id = 1;
            json_get_int(msg, "\"id\"", &id);
            const char *resp_fmt =
                "{\"jsonrpc\":\"2.0\",\"id\":%d,\"result\":{\"isIncomplete\":false,\"items\":["
                "{\"label\":\"fn\",\"kind\":14,\"detail\":\"funcion\"},"
                "{\"label\":\"let\",\"kind\":14,\"detail\":\"variable inmutable\"},"
                "{\"label\":\"let mut\",\"kind\":14,\"detail\":\"variable mutable\"},"
                "{\"label\":\"return\",\"kind\":14,\"detail\":\"retorno\"},"
                "{\"label\":\"defer\",\"kind\":14,\"detail\":\"limpieza LIFO\"},"
                "{\"label\":\"embed\",\"kind\":14,\"detail\":\"bloque C99 nativo\"},"
                "{\"label\":\"struct\",\"kind\":14,\"detail\":\"tipo agregado\"},"
                "{\"label\":\"if\",\"kind\":14},{\"label\":\"else\",\"kind\":14},"
                "{\"label\":\"while\",\"kind\":14},{\"label\":\"for\",\"kind\":14},"
                "{\"label\":\"match\",\"kind\":14},{\"label\":\"pub\",\"kind\":14},"
                "{\"label\":\"i32\",\"kind\":25},{\"label\":\"i64\",\"kind\":25},"
                "{\"label\":\"u32\",\"kind\":25},{\"label\":\"u64\",\"kind\":25},"
                "{\"label\":\"f32\",\"kind\":25},{\"label\":\"f64\",\"kind\":25},"
                "{\"label\":\"bool\",\"kind\":25},{\"label\":\"str\",\"kind\":25},"
                "{\"label\":\"std/io\",\"kind\":9},{\"label\":\"std/fs\",\"kind\":9},"
                "{\"label\":\"std/str\",\"kind\":9},{\"label\":\"std/vec\",\"kind\":9},"
                "{\"label\":\"std/dict\",\"kind\":9},{\"label\":\"std/net\",\"kind\":9},"
                "{\"label\":\"std/http\",\"kind\":9},{\"label\":\"std/json\",\"kind\":9},"
                "{\"label\":\"std/crypto\",\"kind\":9},{\"label\":\"std/threads\",\"kind\":9},"
                "{\"label\":\"std/channel\",\"kind\":9},{\"label\":\"std/result\",\"kind\":9},"
                "{\"label\":\"std/option\",\"kind\":9},{\"label\":\"std/log\",\"kind\":9},"
                "{\"label\":\"std/cli\",\"kind\":9},{\"label\":\"std/regex\",\"kind\":9}"
                "]}}";
            char resp[2048];
            snprintf(resp, sizeof(resp), resp_fmt, id);
            lsp_send(resp);
        } else if (json_has_method(msg, "textDocument/hover")) {
            int id = 1;
            json_get_int(msg, "\"id\"", &id);
            char resp[256];
            snprintf(resp, sizeof(resp),
                "{\"jsonrpc\":\"2.0\",\"id\":%d,\"result\":{\"contents\":{\"kind\":\"markdown\","
                "\"value\":\"**UPL+ v3.0.0** — analisis semantico (`upl_sema`) y backend C99 nativo.\"}}}", id);
            lsp_send(resp);
        } else if (json_has_method(msg, "shutdown")) {
            int id = 1;
            json_get_int(msg, "\"id\"", &id);
            char resp[128];
            snprintf(resp, sizeof(resp), "{\"jsonrpc\":\"2.0\",\"id\":%d,\"result\":null}", id);
            lsp_send(resp);
        } else if (json_has_method(msg, "exit")) {
            free(msg);
            break;
        } else if (json_has_method(msg, "textDocument/didOpen") || json_has_method(msg, "textDocument/didChange")) {
            char uri[512] = "";
            char *text = (char *)malloc(256 * 1024);
            if (text && json_get_str(msg, "\"uri\"", uri, sizeof(uri)) &&
                json_get_str(msg, "\"text\"", text, 256 * 1024)) {
                publish_diags(uri, text);
            }
            free(text);
        }
        free(msg);
    }
    return 0;
}
