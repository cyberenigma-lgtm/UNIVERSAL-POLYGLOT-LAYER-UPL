/*
 * Fuzz harness para lexer.c (libFuzzer / AFL++).
 * Compilar en Linux:
 *   clang -O1 -g -fsanitize=fuzzer,address,undefined tests/fuzz_lexer.c compiler/lexer.c -I compiler -o fuzz_lexer
 */
#include "lexer.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size > 65536) return 0;
    char *buf = (char *)malloc(size + 1);
    if (!buf) return 0;
    if (size > 0) memcpy(buf, data, size);
    buf[size] = '\0';

    Lexer lex;
    lexer_init(&lex, buf);
    for (int steps = 0; steps < 8192; ++steps) {
        Token t = lexer_next_token(&lex);
        TokenType ty = t.type;
        token_free(&t);
        if (ty == TOKEN_EOF) break;
    }

    free(buf);
    return 0;
}
