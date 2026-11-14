#pragma once

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

constexpr size_t LEXER_MAX_SYMBOL_SIZE = 256;

typedef enum {
    TOK_NULL = 0,
    TOK_IDENT,
    TOK_INT,
    TOK_FLOAT,
} token_type_t;

typedef struct {
    token_type_t type;
    char         val[LEXER_MAX_SYMBOL_SIZE];
} token_t;

typedef struct {
    const char *text;
    size_t      pos;
    char        buf[LEXER_MAX_SYMBOL_SIZE];
} lexer_t;

void lexer_init(lexer_t *lexer, const char *_text);

void lexer_deinit(lexer_t *lexer);

token_t lexer_next_token(lexer_t *lexer);
