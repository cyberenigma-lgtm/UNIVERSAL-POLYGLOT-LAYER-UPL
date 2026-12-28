#include "lexer.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void lexer_init(Lexer* lexer, const char* source) {
    lexer->source = source ? source : "";
    lexer->cursor = 0;
    lexer->line = 1;
    lexer->column = 1;
}

static char peek(Lexer* lexer) {
    return lexer->source[lexer->cursor];
}

static char peek_next(Lexer* lexer) {
    if (lexer->source[lexer->cursor] == '\0') return '\0';
    return lexer->source[lexer->cursor + 1];
}

static char advance(Lexer* lexer) {
    char c = lexer->source[lexer->cursor];
    if (c != '\0') {
        lexer->cursor++;
        if (c == '\n') {
            lexer->line++;
            lexer->column = 1;
        } else {
            lexer->column++;
        }
    }
    return c;
}

static void skip_whitespace_and_comments(Lexer* lexer) {
    while (peek(lexer) != '\0') {
        char c = peek(lexer);
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
            advance(lexer);
        } else if (c == '/' && peek_next(lexer) == '/') {
            // Comentario de línea única: // ...
            while (peek(lexer) != '\n' && peek(lexer) != '\0') {
                advance(lexer);
            }
        } else if (c == '/' && peek_next(lexer) == '*') {
            // Comentario multilínea: /* ... */
            advance(lexer); // Consumir '/'
            advance(lexer); // Consumir '*'
            while (peek(lexer) != '\0') {
                if (peek(lexer) == '*' && peek_next(lexer) == '/') {
                    advance(lexer); // Consumir '*'
                    advance(lexer); // Consumir '/'
                    break;
                }
                advance(lexer);
            }
        } else {
            break;
        }
    }
}

static Token create_token(TokenType type, const char* start, size_t length, size_t line, size_t col) {
    Token token;
    token.type = type;
    token.line = line;
    token.column = col;
    token.lexeme = (char*)malloc(length + 1);
    if (token.lexeme) {
        if (length > 0 && start) {
            memcpy(token.lexeme, start, length);
        }
        token.lexeme[length] = '\0';
    }
    return token;
}

static bool is_utf8_lead_or_cont(char c) {
    return ((unsigned char)c) >= 0x80;
}

static bool is_ident_start(char c) {
    return isalpha((unsigned char)c) || c == '_' || is_utf8_lead_or_cont(c);
}

static bool is_ident_char(char c) {
    return isalnum((unsigned char)c) || c == '_' || is_utf8_lead_or_cont(c);
}

static TokenType match_keyword(const char* lexeme) {
    // 1. Modularidad y visibilidad (EN, ES, FR/BE, NL/BE, DE, IT/PT, RU, ZH, JA, KO, AR, HI + Go/Java/C++/JS)
    if (strcmp(lexeme, "module") == 0 || strcmp(lexeme, "modulo") == 0 || strcmp(lexeme, "módulo") == 0 ||
        strcmp(lexeme, "package") == 0 || strcmp(lexeme, "namespace") == 0 ||
        strcmp(lexeme, "modul") == 0 || strcmp(lexeme, "модуль") == 0 ||
        strcmp(lexeme, "模块") == 0 || strcmp(lexeme, "モジュール") == 0 || strcmp(lexeme, "모듈") == 0 ||
        strcmp(lexeme, "وحدة") == 0 || strcmp(lexeme, "मॉड्यूल") == 0)
        return TOKEN_KEYWORD_MODULE;

    if (strcmp(lexeme, "import") == 0 || strcmp(lexeme, "importar") == 0 || strcmp(lexeme, "importer") == 0 ||
        strcmp(lexeme, "include") == 0 || strcmp(lexeme, "require") == 0 ||
        strcmp(lexeme, "importeer") == 0 || strcmp(lexeme, "importiere") == 0 || strcmp(lexeme, "importa") == 0 ||
        strcmp(lexeme, "импорт") == 0 || strcmp(lexeme, "导入") == 0 || strcmp(lexeme, "取り込む") == 0 || strcmp(lexeme, "가져오기") == 0 ||
        strcmp(lexeme, "استيراد") == 0 || strcmp(lexeme, "आयात") == 0)
        return TOKEN_KEYWORD_IMPORT;

    if (strcmp(lexeme, "pub") == 0 || strcmp(lexeme, "publico") == 0 || strcmp(lexeme, "público") == 0 ||
        strcmp(lexeme, "public") == 0 || strcmp(lexeme, "export") == 0 || strcmp(lexeme, "publiek") == 0 || strcmp(lexeme, "oeffentlich") == 0 ||
        strcmp(lexeme, "pubblico") == 0 || strcmp(lexeme, "публичный") == 0 ||
        strcmp(lexeme, "公开") == 0 || strcmp(lexeme, "公開") == 0 || strcmp(lexeme, "공개") == 0 ||
        strcmp(lexeme, "عام") == 0 || strcmp(lexeme, "सार्वजनिक") == 0)
        return TOKEN_KEYWORD_PUB;

    // 2. Subrutinas, variables y estructuras (incl. Python/Go/JS/TS/Nim/Ada/Perl/VB/Lisp/Lua/BASIC/C++/Java/Pascal)
    if (strcmp(lexeme, "fn") == 0 || strcmp(lexeme, "funcion") == 0 || strcmp(lexeme, "función") == 0 ||
        strcmp(lexeme, "def") == 0 || strcmp(lexeme, "func") == 0 || strcmp(lexeme, "function") == 0 ||
        strcmp(lexeme, "proc") == 0 || strcmp(lexeme, "sub") == 0 || strcmp(lexeme, "defun") == 0 ||
        strcmp(lexeme, "fonction") == 0 || strcmp(lexeme, "functie") == 0 || strcmp(lexeme, "funktion") == 0 ||
        strcmp(lexeme, "funzione") == 0 || strcmp(lexeme, "função") == 0 || strcmp(lexeme, "функция") == 0 ||
        strcmp(lexeme, "函数") == 0 || strcmp(lexeme, "関数") == 0 || strcmp(lexeme, "함수") == 0 ||
        strcmp(lexeme, "دالة") == 0 || strcmp(lexeme, "फलन") == 0)
        return TOKEN_KEYWORD_FN;

    if (strcmp(lexeme, "let") == 0 || strcmp(lexeme, "var") == 0 || strcmp(lexeme, "local") == 0 || strcmp(lexeme, "dim") == 0 ||
        strcmp(lexeme, "sea") == 0 || strcmp(lexeme, "soit") == 0 ||
        strcmp(lexeme, "laat") == 0 || strcmp(lexeme, "lass") == 0 || strcmp(lexeme, "пусть") == 0 ||
        strcmp(lexeme, "令") == 0 || strcmp(lexeme, "変数") == 0 || strcmp(lexeme, "변수") == 0 ||
        strcmp(lexeme, "متغير") == 0 || strcmp(lexeme, "मान") == 0)
        return TOKEN_KEYWORD_LET;

    if (strcmp(lexeme, "mut") == 0 || strcmp(lexeme, "mutable") == 0 || strcmp(lexeme, "veranderlijk") == 0 ||
        strcmp(lexeme, "veraenderlich") == 0 || strcmp(lexeme, "изменяемый") == 0 ||
        strcmp(lexeme, "可变") == 0 || strcmp(lexeme, "可変") == 0 || strcmp(lexeme, "가변") == 0)
        return TOKEN_KEYWORD_MUT;

    if (strcmp(lexeme, "const") == 0 || strcmp(lexeme, "constante") == 0 || strcmp(lexeme, "constexpr") == 0 ||
        strcmp(lexeme, "final") == 0 || strcmp(lexeme, "konstante") == 0 ||
        strcmp(lexeme, "константа") == 0 || strcmp(lexeme, "常量") == 0 || strcmp(lexeme, "定数") == 0 || strcmp(lexeme, "상수") == 0)
        return TOKEN_KEYWORD_CONST;

    if (strcmp(lexeme, "struct") == 0 || strcmp(lexeme, "record") == 0 || strcmp(lexeme, "estructura") == 0 || strcmp(lexeme, "structure") == 0 ||
        strcmp(lexeme, "structuur") == 0 || strcmp(lexeme, "struktur") == 0 || strcmp(lexeme, "struttura") == 0 ||
        strcmp(lexeme, "estrutura") == 0 || strcmp(lexeme, "структура") == 0 ||
        strcmp(lexeme, "结构体") == 0 || strcmp(lexeme, "構造体") == 0 || strcmp(lexeme, "구조체") == 0)
        return TOKEN_KEYWORD_STRUCT;

    // 3. Control de flujo
    if (strcmp(lexeme, "if") == 0 || strcmp(lexeme, "si") == 0 || strcmp(lexeme, "als") == 0 ||
        strcmp(lexeme, "wenn") == 0 || strcmp(lexeme, "se") == 0 || strcmp(lexeme, "если") == 0 ||
        strcmp(lexeme, "如果") == 0 || strcmp(lexeme, "もし") == 0 || strcmp(lexeme, "만약") == 0 ||
        strcmp(lexeme, "اذا") == 0 || strcmp(lexeme, "यदि") == 0)
        return TOKEN_KEYWORD_IF;

    if (strcmp(lexeme, "else") == 0 || strcmp(lexeme, "sino") == 0 || strcmp(lexeme, "sinon") == 0 ||
        strcmp(lexeme, "anders") == 0 || strcmp(lexeme, "sonst") == 0 || strcmp(lexeme, "altrimenti") == 0 ||
        strcmp(lexeme, "senao") == 0 || strcmp(lexeme, "senão") == 0 || strcmp(lexeme, "иначе") == 0 ||
        strcmp(lexeme, "否则") == 0 || strcmp(lexeme, "そうでなければ") == 0 || strcmp(lexeme, "아니면") == 0 ||
        strcmp(lexeme, "والا") == 0 || strcmp(lexeme, "अन्यथा") == 0)
        return TOKEN_KEYWORD_ELSE;

    if (strcmp(lexeme, "while") == 0 || strcmp(lexeme, "mientras") == 0 || strcmp(lexeme, "tantque") == 0 ||
        strcmp(lexeme, "terwijl") == 0 || strcmp(lexeme, "solange") == 0 || strcmp(lexeme, "mentre") == 0 ||
        strcmp(lexeme, "enquanto") == 0 || strcmp(lexeme, "пока") == 0 ||
        strcmp(lexeme, "当") == 0 || strcmp(lexeme, "の間") == 0 || strcmp(lexeme, "동안") == 0 ||
        strcmp(lexeme, "طالما") == 0 || strcmp(lexeme, "जबतक") == 0)
        return TOKEN_KEYWORD_WHILE;

    if (strcmp(lexeme, "for") == 0 || strcmp(lexeme, "para") == 0 || strcmp(lexeme, "pour") == 0 ||
        strcmp(lexeme, "voor") == 0 || strcmp(lexeme, "fuer") == 0 || strcmp(lexeme, "für") == 0 ||
        strcmp(lexeme, "per") == 0 || strcmp(lexeme, "для") == 0 ||
        strcmp(lexeme, "循环") == 0 || strcmp(lexeme, "繰り返し") == 0 || strcmp(lexeme, "반복") == 0 ||
        strcmp(lexeme, "لكل") == 0 || strcmp(lexeme, "केलिए") == 0)
        return TOKEN_KEYWORD_FOR;

    if (strcmp(lexeme, "return") == 0 || strcmp(lexeme, "retornar") == 0 || strcmp(lexeme, "retourner") == 0 ||
        strcmp(lexeme, "retourneer") == 0 || strcmp(lexeme, "zurueck") == 0 || strcmp(lexeme, "zurück") == 0 ||
        strcmp(lexeme, "ritorna") == 0 || strcmp(lexeme, "retorne") == 0 || strcmp(lexeme, "вернуть") == 0 ||
        strcmp(lexeme, "返回") == 0 || strcmp(lexeme, "戻す") == 0 || strcmp(lexeme, "반환") == 0 ||
        strcmp(lexeme, "ارجاع") == 0 || strcmp(lexeme, "लौटाएं") == 0)
        return TOKEN_KEYWORD_RETURN;

    if (strcmp(lexeme, "break") == 0 || strcmp(lexeme, "romper") == 0 || strcmp(lexeme, "casser") == 0 ||
        strcmp(lexeme, "breek") == 0 || strcmp(lexeme, "abbrechen") == 0 || strcmp(lexeme, "interrompi") == 0 ||
        strcmp(lexeme, "прервать") == 0 || strcmp(lexeme, "跳出") == 0 || strcmp(lexeme, "中断") == 0 || strcmp(lexeme, "중단") == 0)
        return TOKEN_KEYWORD_BREAK;

    if (strcmp(lexeme, "continue") == 0 || strcmp(lexeme, "continuar") == 0 || strcmp(lexeme, "continuer") == 0 ||
        strcmp(lexeme, "doorgaan") == 0 || strcmp(lexeme, "weiter") == 0 || strcmp(lexeme, "continua") == 0 ||
        strcmp(lexeme, "продолжить") == 0 || strcmp(lexeme, "继续") == 0 || strcmp(lexeme, "続行") == 0 || strcmp(lexeme, "계속") == 0)
        return TOKEN_KEYWORD_CONTINUE;

    if (strcmp(lexeme, "defer") == 0 || strcmp(lexeme, "diferir") == 0 || strcmp(lexeme, "posponer") == 0 ||
        strcmp(lexeme, "differer") == 0 || strcmp(lexeme, "différer") == 0 || strcmp(lexeme, "uitstellen") == 0 ||
        strcmp(lexeme, "aufschieben") == 0 || strcmp(lexeme, "отложить") == 0 ||
        strcmp(lexeme, "延迟") == 0 || strcmp(lexeme, "遅延") == 0 || strcmp(lexeme, "지연") == 0)
        return TOKEN_KEYWORD_DEFER;

    if (strcmp(lexeme, "enum") == 0 || strcmp(lexeme, "enumeracion") == 0 || strcmp(lexeme, "enumeración") == 0 ||
        strcmp(lexeme, "enumeration") == 0 || strcmp(lexeme, "перечисление") == 0 ||
        strcmp(lexeme, "枚举") == 0 || strcmp(lexeme, "列挙") == 0 || strcmp(lexeme, "열거") == 0)
        return TOKEN_KEYWORD_ENUM;

    if (strcmp(lexeme, "match") == 0 || strcmp(lexeme, "switch") == 0 || strcmp(lexeme, "segun") == 0 || strcmp(lexeme, "según") == 0 ||
        strcmp(lexeme, "selon") == 0 || strcmp(lexeme, "keuze") == 0 || strcmp(lexeme, "auswahl") == 0 ||
        strcmp(lexeme, "выбор") == 0 || strcmp(lexeme, "匹配") == 0 || strcmp(lexeme, "一致") == 0 || strcmp(lexeme, "매치") == 0)
        return TOKEN_KEYWORD_MATCH;

    if (strcmp(lexeme, "case") == 0 || strcmp(lexeme, "caso") == 0 || strcmp(lexeme, "cas") == 0 ||
        strcmp(lexeme, "geval") == 0 || strcmp(lexeme, "fall") == 0 || strcmp(lexeme, "случай") == 0 ||
        strcmp(lexeme, "分支") == 0 || strcmp(lexeme, "場合") == 0 || strcmp(lexeme, "경우") == 0)
        return TOKEN_KEYWORD_CASE;

    if (strcmp(lexeme, "default") == 0 || strcmp(lexeme, "defecto") == 0 || strcmp(lexeme, "defaut") == 0 ||
        strcmp(lexeme, "défaut") == 0 || strcmp(lexeme, "standaard") == 0 || strcmp(lexeme, "standard") == 0 ||
        strcmp(lexeme, "по_умолчанию") == 0 || strcmp(lexeme, "默认") == 0 || strcmp(lexeme, "既定") == 0 || strcmp(lexeme, "기본") == 0)
        return TOKEN_KEYWORD_DEFAULT;

    // 4. Conversión de tipos y operadores lógicos textuales
    if (strcmp(lexeme, "as") == 0 || strcmp(lexeme, "como") == 0 || strcmp(lexeme, "comme") == 0 ||
        strcmp(lexeme, "как") == 0 || strcmp(lexeme, "作为") == 0 || strcmp(lexeme, "として") == 0 || strcmp(lexeme, "으로서") == 0)
        return TOKEN_KEYWORD_AS;

    if (strcmp(lexeme, "comp3") == 0) return TOKEN_KEYWORD_COMP3;

    if (strcmp(lexeme, "and") == 0 || strcmp(lexeme, "et") == 0 || strcmp(lexeme, "en") == 0 ||
        strcmp(lexeme, "und") == 0 || strcmp(lexeme, "и") == 0 || strcmp(lexeme, "且") == 0 ||
        strcmp(lexeme, "かつ") == 0 || strcmp(lexeme, "그리고") == 0)
        return TOKEN_OP_AND;

    if (strcmp(lexeme, "or") == 0 || strcmp(lexeme, "ou") == 0 || strcmp(lexeme, "of") == 0 ||
        strcmp(lexeme, "oder") == 0 || strcmp(lexeme, "или") == 0 || strcmp(lexeme, "或") == 0 ||
        strcmp(lexeme, "または") == 0 || strcmp(lexeme, "또는") == 0)
        return TOKEN_OP_OR;

    if (strcmp(lexeme, "not") == 0 || strcmp(lexeme, "non") == 0 || strcmp(lexeme, "niet") == 0 ||
        strcmp(lexeme, "nicht") == 0 || strcmp(lexeme, "не") == 0 || strcmp(lexeme, "非") == 0 ||
        strcmp(lexeme, "でない") == 0 || strcmp(lexeme, "아님") == 0)
        return TOKEN_OP_NOT;

    // 5. Bloques nativos e inline
    if (strcmp(lexeme, "asm") == 0 || strcmp(lexeme, "ensamblador") == 0) return TOKEN_KEYWORD_ASM;
    if (strcmp(lexeme, "embed") == 0 || strcmp(lexeme, "incrustar") == 0 || strcmp(lexeme, "integrer") == 0 ||
        strcmp(lexeme, "intégrer") == 0 || strcmp(lexeme, "встроить") == 0 ||
        strcmp(lexeme, "嵌入") == 0 || strcmp(lexeme, "埋込") == 0 || strcmp(lexeme, "내장") == 0)
        return TOKEN_KEYWORD_EMBED;

    // 6. Extensiones Soberanas (Tipos Afines, Concurrencia y Jerarquía de Locks)
    if (strcmp(lexeme, "own") == 0 || strcmp(lexeme, "propio") == 0 || strcmp(lexeme, "propre") == 0 ||
        strcmp(lexeme, "eigen") == 0 || strcmp(lexeme, "besitz") == 0 || strcmp(lexeme, "владеть") == 0 ||
        strcmp(lexeme, "独占") == 0 || strcmp(lexeme, "所有") == 0 || strcmp(lexeme, "소유") == 0)
        return TOKEN_KEYWORD_OWN;

    if (strcmp(lexeme, "move") == 0 || strcmp(lexeme, "mover") == 0 || strcmp(lexeme, "deplacer") == 0 ||
        strcmp(lexeme, "déplacer") == 0 || strcmp(lexeme, "verplaats") == 0 || strcmp(lexeme, "bewege") == 0 ||
        strcmp(lexeme, "переместить") == 0 || strcmp(lexeme, "移动") == 0 || strcmp(lexeme, "移動") == 0 || strcmp(lexeme, "이동") == 0)
        return TOKEN_KEYWORD_MOVE;

    if (strcmp(lexeme, "lock_rank") == 0 || strcmp(lexeme, "rango_bloqueo") == 0) return TOKEN_KEYWORD_LOCK_RANK;

    if (strcmp(lexeme, "shared") == 0 || strcmp(lexeme, "compartido") == 0 || strcmp(lexeme, "partage") == 0 ||
        strcmp(lexeme, "partagé") == 0 || strcmp(lexeme, "gedeeld") == 0 || strcmp(lexeme, "geteilt") == 0 ||
        strcmp(lexeme, "общий") == 0 || strcmp(lexeme, "共享") == 0 || strcmp(lexeme, "共有") == 0 || strcmp(lexeme, "공유") == 0)
        return TOKEN_KEYWORD_SHARED;

    if (strcmp(lexeme, "readonly") == 0 || strcmp(lexeme, "solo_lectura") == 0 || strcmp(lexeme, "lecture_seule") == 0 ||
        strcmp(lexeme, "alleen_lezen") == 0 || strcmp(lexeme, "schreibgeschuetzt") == 0 || strcmp(lexeme, "только_чтение") == 0 ||
        strcmp(lexeme, "只读") == 0 || strcmp(lexeme, "読取専用") == 0 || strcmp(lexeme, "읽기전용") == 0)
        return TOKEN_KEYWORD_READONLY;

    return TOKEN_IDENTIFIER;
}

static Token read_identifier_or_keyword(Lexer* lexer) {
    size_t start_cursor = lexer->cursor;
    size_t start_col = lexer->column;
    size_t start_line = lexer->line;

    while (is_ident_char(peek(lexer))) {
        advance(lexer);
    }

    size_t length = lexer->cursor - start_cursor;
    const char* start_ptr = &lexer->source[start_cursor];
    
    char* temp = (char*)malloc(length + 1);
    if (!temp) {
        return create_token(TOKEN_ERROR, "Error de asignacion de memoria", 30, start_line, start_col);
    }
    memcpy(temp, start_ptr, length);
    temp[length] = '\0';
    
    TokenType type = match_keyword(temp);
    free(temp);

    return create_token(type, start_ptr, length, start_line, start_col);
}

static Token read_number(Lexer* lexer) {
    size_t start_cursor = lexer->cursor;
    size_t start_col = lexer->column;
    size_t start_line = lexer->line;
    bool is_float = false;

    // Soporte para literales hexadecimales: 0x... / 0X...
    if (peek(lexer) == '0' && (peek_next(lexer) == 'x' || peek_next(lexer) == 'X')) {
        advance(lexer); // '0'
        advance(lexer); // 'x' o 'X'
        while (isxdigit((unsigned char)peek(lexer))) {
            advance(lexer);
        }
        size_t length = lexer->cursor - start_cursor;
        return create_token(TOKEN_LITERAL_INT, &lexer->source[start_cursor], length, start_line, start_col);
    }

    // Soporte para literales binarios: 0b... / 0B...
    if (peek(lexer) == '0' && (peek_next(lexer) == 'b' || peek_next(lexer) == 'B')) {
        advance(lexer); // '0'
        advance(lexer); // 'b' o 'B'
        while (peek(lexer) == '0' || peek(lexer) == '1') {
            advance(lexer);
        }
        size_t length = lexer->cursor - start_cursor;
        return create_token(TOKEN_LITERAL_INT, &lexer->source[start_cursor], length, start_line, start_col);
    }

    while (isdigit((unsigned char)peek(lexer))) {
        advance(lexer);
    }

    if (peek(lexer) == '.' && isdigit((unsigned char)peek_next(lexer))) {
        is_float = true;
        advance(lexer); // Consumir '.'
        while (isdigit((unsigned char)peek(lexer))) {
            advance(lexer);
        }
    }

    size_t length = lexer->cursor - start_cursor;
    return create_token(is_float ? TOKEN_LITERAL_FLOAT : TOKEN_LITERAL_INT, 
                        &lexer->source[start_cursor], length, start_line, start_col);
}

static Token read_string(Lexer* lexer) {
    size_t start_col = lexer->column;
    size_t start_line = lexer->line;
    advance(lexer); // Consumir '"' inicial
    size_t start_cursor = lexer->cursor;

    while (peek(lexer) != '"' && peek(lexer) != '\0') {
        if (peek(lexer) == '\\' && peek_next(lexer) != '\0') {
            advance(lexer); // Consumir caracter de escape '\\'
        }
        advance(lexer);
    }

    if (peek(lexer) == '\0') {
        return create_token(TOKEN_ERROR, "String literal no cerrado antes de EOF", 38, start_line, start_col);
    }

    size_t length = lexer->cursor - start_cursor;
    const char* start_ptr = &lexer->source[start_cursor];
    advance(lexer); // Consumir '"' final

    return create_token(TOKEN_LITERAL_STRING, start_ptr, length, start_line, start_col);
}

Token read_raw_block_body(Lexer* lexer, size_t start_line, size_t start_col) {
    size_t start_cursor = lexer->cursor;
    int brace_count = 1;

    while (brace_count > 0 && peek(lexer) != '\0') {
        char c = peek(lexer);

        // Omitir comentarios de una sola linea // para no confundir apostrofes
        if (c == '/' && peek_next(lexer) == '/') {
            advance(lexer); advance(lexer);
            while (peek(lexer) != '\n' && peek(lexer) != '\0') {
                advance(lexer);
            }
            continue;
        }

        // Omitir comentarios multilínea /* ... */
        if (c == '/' && peek_next(lexer) == '*') {
            advance(lexer); advance(lexer);
            while (peek(lexer) != '\0') {
                if (peek(lexer) == '*' && peek_next(lexer) == '/') {
                    advance(lexer); advance(lexer);
                    break;
                }
                advance(lexer);
            }
            continue;
        }

        if (c == '"' || c == '\'') {
            char quote = advance(lexer);
            while (peek(lexer) != quote && peek(lexer) != '\0') {
                if (peek(lexer) == '\\' && peek_next(lexer) != '\0') advance(lexer);
                advance(lexer);
            }
            if (peek(lexer) != '\0') advance(lexer);
            continue;
        }
        if (c == '{') brace_count++;
        if (c == '}') {
            brace_count--;
            if (brace_count == 0) {
                size_t length = lexer->cursor - start_cursor;
                advance(lexer); // Consumir '}' final
                return create_token(TOKEN_RAW_BLOCK, &lexer->source[start_cursor], length, start_line, start_col);
            }
        }
        advance(lexer);
    }

    return create_token(TOKEN_ERROR, "Bloque raw no cerrado antes de EOF", 34, start_line, start_col);
}

Token read_raw_block(Lexer* lexer) {
    skip_whitespace_and_comments(lexer);
    if (peek(lexer) != '{') {
        return create_token(TOKEN_ERROR, "Se esperaba '{' para iniciar bloque raw", 39, lexer->line, lexer->column);
    }

    size_t start_col = lexer->column;
    size_t start_line = lexer->line;
    advance(lexer); // Consumir '{'
    return read_raw_block_body(lexer, start_line, start_col);
}

Token lexer_next_token(Lexer* lexer) {
    skip_whitespace_and_comments(lexer);

    size_t start_col = lexer->column;
    size_t start_line = lexer->line;
    char c = peek(lexer);

    if (c == '\0') {
        return create_token(TOKEN_EOF, "", 0, start_line, start_col);
    }

    if (is_ident_start(c)) {
        return read_identifier_or_keyword(lexer);
    }

    if (isdigit((unsigned char)c)) {
        return read_number(lexer);
    }

    if (c == '"') {
        return read_string(lexer);
    }

    advance(lexer); // Avanzar cursor para operadores y delimitadores

    // Operadores de múltiples caracteres y asignaciones compuestas
    if (c == '=') {
        if (peek(lexer) == '=') { advance(lexer); return create_token(TOKEN_OP_EQUAL, "==", 2, start_line, start_col); }
        if (peek(lexer) == '>') { advance(lexer); return create_token(TOKEN_FAT_ARROW, "=>", 2, start_line, start_col); }
        return create_token(TOKEN_OP_ASSIGN, "=", 1, start_line, start_col);
    }
    if (c == '!') {
        if (peek(lexer) == '=') { advance(lexer); return create_token(TOKEN_OP_NOT_EQUAL, "!=", 2, start_line, start_col); }
        return create_token(TOKEN_OP_NOT, "!", 1, start_line, start_col);
    }
    if (c == '<') {
        if (peek(lexer) == '<') {
            advance(lexer);
            if (peek(lexer) == '=') { advance(lexer); return create_token(TOKEN_OP_SHL_ASSIGN, "<<=", 3, start_line, start_col); }
            return create_token(TOKEN_OP_SHL, "<<", 2, start_line, start_col);
        }
        if (peek(lexer) == '=') { advance(lexer); return create_token(TOKEN_OP_LESS_EQUAL, "<=", 2, start_line, start_col); }
        return create_token(TOKEN_OP_LESS, "<", 1, start_line, start_col);
    }
    if (c == '>') {
        if (peek(lexer) == '>') {
            advance(lexer);
            if (peek(lexer) == '=') { advance(lexer); return create_token(TOKEN_OP_SHR_ASSIGN, ">>=", 3, start_line, start_col); }
            return create_token(TOKEN_OP_SHR, ">>", 2, start_line, start_col);
        }
        if (peek(lexer) == '=') { advance(lexer); return create_token(TOKEN_OP_GREATER_EQUAL, ">=", 2, start_line, start_col); }
        return create_token(TOKEN_OP_GREATER, ">", 1, start_line, start_col);
    }
    if (c == '-') {
        if (peek(lexer) == '>') { advance(lexer); return create_token(TOKEN_DELIM_ARROW, "->", 2, start_line, start_col); }
        if (peek(lexer) == '=') { advance(lexer); return create_token(TOKEN_OP_SUB_ASSIGN, "-=", 2, start_line, start_col); }
        return create_token(TOKEN_OP_SUB, "-", 1, start_line, start_col);
    }
    if (c == '+') {
        if (peek(lexer) == '=') { advance(lexer); return create_token(TOKEN_OP_ADD_ASSIGN, "+=", 2, start_line, start_col); }
        return create_token(TOKEN_OP_ADD, "+", 1, start_line, start_col);
    }
    if (c == '*') {
        if (peek(lexer) == '=') { advance(lexer); return create_token(TOKEN_OP_MUL_ASSIGN, "*=", 2, start_line, start_col); }
        return create_token(TOKEN_OP_MUL, "*", 1, start_line, start_col);
    }
    if (c == '/') {
        if (peek(lexer) == '=') { advance(lexer); return create_token(TOKEN_OP_DIV_ASSIGN, "/=", 2, start_line, start_col); }
        return create_token(TOKEN_OP_DIV, "/", 1, start_line, start_col);
    }
    if (c == '%') {
        if (peek(lexer) == '=') { advance(lexer); return create_token(TOKEN_OP_MOD_ASSIGN, "%=", 2, start_line, start_col); }
        return create_token(TOKEN_OP_MOD, "%", 1, start_line, start_col);
    }
    if (c == '&') {
        if (peek(lexer) == '&') { advance(lexer); return create_token(TOKEN_OP_AND, "&&", 2, start_line, start_col); }
        if (peek(lexer) == '=') { advance(lexer); return create_token(TOKEN_OP_AND_ASSIGN, "&=", 2, start_line, start_col); }
        return create_token(TOKEN_OP_BIT_AND, "&", 1, start_line, start_col);
    }
    if (c == '|') {
        if (peek(lexer) == '|') { advance(lexer); return create_token(TOKEN_OP_OR, "||", 2, start_line, start_col); }
        if (peek(lexer) == '=') { advance(lexer); return create_token(TOKEN_OP_OR_ASSIGN, "|=", 2, start_line, start_col); }
        return create_token(TOKEN_OP_BIT_OR, "|", 1, start_line, start_col);
    }
    if (c == '^') {
        if (peek(lexer) == '=') { advance(lexer); return create_token(TOKEN_OP_XOR_ASSIGN, "^=", 2, start_line, start_col); }
        return create_token(TOKEN_OP_XOR, "^", 1, start_line, start_col);
    }
    if (c == '~') {
        return create_token(TOKEN_OP_BIT_NOT, "~", 1, start_line, start_col);
    }

    // Delimitadores y símbolos de un solo caracter
    switch (c) {
        case '(': return create_token(TOKEN_DELIM_LPAREN, "(", 1, start_line, start_col);
        case ')': return create_token(TOKEN_DELIM_RPAREN, ")", 1, start_line, start_col);
        case '{': return create_token(TOKEN_DELIM_LBRACE, "{", 1, start_line, start_col);
        case '}': return create_token(TOKEN_DELIM_RBRACE, "}", 1, start_line, start_col);
        case '[': return create_token(TOKEN_DELIM_LBRACKET, "[", 1, start_line, start_col);
        case ']': return create_token(TOKEN_DELIM_RBRACKET, "]", 1, start_line, start_col);
        case ';': return create_token(TOKEN_DELIM_SEMICOLON, ";", 1, start_line, start_col);
        case ',': return create_token(TOKEN_DELIM_COMMA, ",", 1, start_line, start_col);
        case ':': return create_token(TOKEN_DELIM_COLON, ":", 1, start_line, start_col);
        case '.': return create_token(TOKEN_DELIM_DOT, ".", 1, start_line, start_col);
        case '@': return create_token(TOKEN_AT, "@", 1, start_line, start_col);
    }

    return create_token(TOKEN_ERROR, &lexer->source[lexer->cursor - 1], 1, start_line, start_col);
}

void token_free(Token* token) {
    if (token && token->lexeme) {
        free(token->lexeme);
        token->lexeme = NULL;
    }
}

const char* token_type_name(TokenType type) {
    switch (type) {
        case TOKEN_EOF:            return "TOKEN_EOF";
        case TOKEN_ERROR:          return "TOKEN_ERROR";
        case TOKEN_IDENTIFIER:     return "TOKEN_IDENTIFIER";
        case TOKEN_LITERAL_INT:    return "TOKEN_LITERAL_INT";
        case TOKEN_LITERAL_FLOAT:  return "TOKEN_LITERAL_FLOAT";
        case TOKEN_LITERAL_STRING: return "TOKEN_LITERAL_STRING";
        case TOKEN_RAW_BLOCK:      return "TOKEN_RAW_BLOCK";
        case TOKEN_KEYWORD_MODULE: return "TOKEN_KEYWORD_MODULE";
        case TOKEN_KEYWORD_IMPORT: return "TOKEN_KEYWORD_IMPORT";
        case TOKEN_KEYWORD_PUB:    return "TOKEN_KEYWORD_PUB";
        case TOKEN_KEYWORD_FN:     return "TOKEN_KEYWORD_FN";
        case TOKEN_KEYWORD_LET:    return "TOKEN_KEYWORD_LET";
        case TOKEN_KEYWORD_MUT:    return "TOKEN_KEYWORD_MUT";
        case TOKEN_KEYWORD_CONST:  return "TOKEN_KEYWORD_CONST";
        case TOKEN_KEYWORD_STRUCT: return "TOKEN_KEYWORD_STRUCT";
        case TOKEN_KEYWORD_IF:     return "TOKEN_KEYWORD_IF";
        case TOKEN_KEYWORD_ELSE:   return "TOKEN_KEYWORD_ELSE";
        case TOKEN_KEYWORD_WHILE:  return "TOKEN_KEYWORD_WHILE";
        case TOKEN_KEYWORD_FOR:    return "TOKEN_KEYWORD_FOR";
        case TOKEN_KEYWORD_RETURN: return "TOKEN_KEYWORD_RETURN";
        case TOKEN_KEYWORD_AS:     return "TOKEN_KEYWORD_AS";
        case TOKEN_KEYWORD_COMP3:  return "TOKEN_KEYWORD_COMP3";
        case TOKEN_KEYWORD_ASM:    return "TOKEN_KEYWORD_ASM";
        case TOKEN_KEYWORD_EMBED:  return "TOKEN_KEYWORD_EMBED";
        case TOKEN_KEYWORD_BREAK:  return "TOKEN_KEYWORD_BREAK";
        case TOKEN_KEYWORD_CONTINUE: return "TOKEN_KEYWORD_CONTINUE";
        case TOKEN_KEYWORD_DEFER:  return "TOKEN_KEYWORD_DEFER";
        case TOKEN_KEYWORD_ENUM:   return "TOKEN_KEYWORD_ENUM";
        case TOKEN_KEYWORD_MATCH:  return "TOKEN_KEYWORD_MATCH";
        case TOKEN_KEYWORD_CASE:   return "TOKEN_KEYWORD_CASE";
        case TOKEN_KEYWORD_DEFAULT:return "TOKEN_KEYWORD_DEFAULT";
        case TOKEN_FAT_ARROW:      return "TOKEN_FAT_ARROW";
        case TOKEN_KEYWORD_OWN:    return "TOKEN_KEYWORD_OWN";
        case TOKEN_KEYWORD_MOVE:   return "TOKEN_KEYWORD_MOVE";
        case TOKEN_KEYWORD_LOCK_RANK: return "TOKEN_KEYWORD_LOCK_RANK";
        case TOKEN_KEYWORD_SHARED: return "TOKEN_KEYWORD_SHARED";
        case TOKEN_KEYWORD_READONLY: return "TOKEN_KEYWORD_READONLY";
        case TOKEN_OP_ASSIGN:      return "TOKEN_OP_ASSIGN";
        case TOKEN_OP_EQUAL:       return "TOKEN_OP_EQUAL";
        case TOKEN_OP_NOT_EQUAL:   return "TOKEN_OP_NOT_EQUAL";
        case TOKEN_OP_ADD:         return "TOKEN_OP_ADD";
        case TOKEN_OP_SUB:         return "TOKEN_OP_SUB";
        case TOKEN_OP_MUL:         return "TOKEN_OP_MUL";
        case TOKEN_OP_DIV:         return "TOKEN_OP_DIV";
        case TOKEN_OP_MOD:         return "TOKEN_OP_MOD";
        case TOKEN_OP_LESS:        return "TOKEN_OP_LESS";
        case TOKEN_OP_GREATER:     return "TOKEN_OP_GREATER";
        case TOKEN_OP_LESS_EQUAL:  return "TOKEN_OP_LESS_EQUAL";
        case TOKEN_OP_GREATER_EQUAL:return "TOKEN_OP_GREATER_EQUAL";
        case TOKEN_OP_AND:         return "TOKEN_OP_AND";
        case TOKEN_OP_OR:          return "TOKEN_OP_OR";
        case TOKEN_OP_NOT:         return "TOKEN_OP_NOT";
        case TOKEN_OP_XOR:         return "TOKEN_OP_XOR";
        case TOKEN_OP_BIT_AND:     return "TOKEN_OP_BIT_AND";
        case TOKEN_OP_BIT_OR:      return "TOKEN_OP_BIT_OR";
        case TOKEN_OP_BIT_NOT:     return "TOKEN_OP_BIT_NOT";
        case TOKEN_OP_SHL:         return "TOKEN_OP_SHL";
        case TOKEN_OP_SHR:         return "TOKEN_OP_SHR";
        case TOKEN_OP_ADD_ASSIGN:  return "TOKEN_OP_ADD_ASSIGN";
        case TOKEN_OP_SUB_ASSIGN:  return "TOKEN_OP_SUB_ASSIGN";
        case TOKEN_OP_MUL_ASSIGN:  return "TOKEN_OP_MUL_ASSIGN";
        case TOKEN_OP_DIV_ASSIGN:  return "TOKEN_OP_DIV_ASSIGN";
        case TOKEN_OP_MOD_ASSIGN:  return "TOKEN_OP_MOD_ASSIGN";
        case TOKEN_OP_AND_ASSIGN:  return "TOKEN_OP_AND_ASSIGN";
        case TOKEN_OP_OR_ASSIGN:   return "TOKEN_OP_OR_ASSIGN";
        case TOKEN_OP_XOR_ASSIGN:  return "TOKEN_OP_XOR_ASSIGN";
        case TOKEN_OP_SHL_ASSIGN:  return "TOKEN_OP_SHL_ASSIGN";
        case TOKEN_OP_SHR_ASSIGN:  return "TOKEN_OP_SHR_ASSIGN";
        case TOKEN_DELIM_LPAREN:   return "TOKEN_DELIM_LPAREN";
        case TOKEN_DELIM_RPAREN:   return "TOKEN_DELIM_RPAREN";
        case TOKEN_DELIM_LBRACE:   return "TOKEN_DELIM_LBRACE";
        case TOKEN_DELIM_RBRACE:   return "TOKEN_DELIM_RBRACE";
        case TOKEN_DELIM_LBRACKET: return "TOKEN_DELIM_LBRACKET";
        case TOKEN_DELIM_RBRACKET: return "TOKEN_DELIM_RBRACKET";
        case TOKEN_DELIM_SEMICOLON:return "TOKEN_DELIM_SEMICOLON";
        case TOKEN_DELIM_COMMA:    return "TOKEN_DELIM_COMMA";
        case TOKEN_DELIM_COLON:    return "TOKEN_DELIM_COLON";
        case TOKEN_DELIM_DOT:      return "TOKEN_DELIM_DOT";
        case TOKEN_DELIM_ARROW:    return "TOKEN_DELIM_ARROW";
        case TOKEN_AT:             return "TOKEN_AT";
        default:                   return "UNKNOWN";
    }
}
