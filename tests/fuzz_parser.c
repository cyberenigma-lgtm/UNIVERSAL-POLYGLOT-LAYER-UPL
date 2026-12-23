/*
 * Fuzz harness para lexer.c + upl_parser.c + upl_sema.c (libFuzzer / AFL++).
 * Compilar en Linux:
 *   clang -O1 -g -fsanitize=fuzzer,address,undefined \
 *     tests/fuzz_parser.c compiler/lexer.c compiler/upl_arena.c \
 *     compiler/upl_ast.c compiler/upl_parser.c compiler/upl_sema.c \
 *     -I compiler -o fuzz_parser
 */
#include "lexer.h"
#include "upl_arena.h"
#include "upl_ast.h"
#include "upl_parser.h"
#include "upl_sema.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size > 32768) return 0;
    char *buf = (char *)malloc(size + 1);
    if (!buf) return 0;
    if (size > 0) memcpy(buf, data, size);
    buf[size] = '\0';

    UPL_Arena arena;
    upl_arena_init(&arena, 65536);

    Lexer lex;
    lexer_init(&lex, buf);

    UplParser parser;
    upl_parser_init(&parser, &lex, &arena);

    UplAstNode *prog = upl_parser_parse_program(&parser);
    if (!parser.had_error && prog) {
        UplSema sema;
        upl_sema_init(&sema, "<fuzz>");
        upl_sema_check(&sema, prog);
    }

    upl_parser_free(&parser);
    upl_arena_free(&arena);
    free(buf);
    return 0;
}
