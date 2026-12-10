#pragma once

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <common.h>

constexpr size_t LEXER_MAX_SYMBOL_SIZE = 256;

typedef enum {
    TOK_NULL = 0,
    TOK_IDENT,
    TOK_INT,

    TOK_FLOAT,
    TOK_PLUS,
    TOK_MINUS,
    TOK_STAR,
    TOK_SLASH,

    TOK_EQ,

    TOK_LPAREN,    // (
    TOK_RPAREN,    // )
    TOK_LBRACKET,  // [
    TOK_RBRACKET,  // ]
    TOK_LBRACE,    // {
    TOK_RBRACE,    // }

    TOK_SEMICOLON, // ;
} token_kind_t;

extern char *tok_kind_name[];

typedef struct {
    token_kind_t kind;
    char         val[LEXER_MAX_SYMBOL_SIZE];
    size_t       line;
    size_t       chpos;
} token_t;

inline void print_token(token_t tok)
{
    printf("type: %s, val: %s, line: %lld, chpos: %lld\n", tok_kind_name[tok.kind], tok.val, tok.line, tok.chpos);
}

typedef struct {
    compiler_context_t *ctx;
    const char         *text;
    size_t              pos;
    size_t              chpos;
    size_t              line;
} lexer_t;

void lexer_init(lexer_t *lexer, compiler_context_t *ctx, const char *_text);

void lexer_deinit(lexer_t *lexer);

token_t lexer_next_token(lexer_t *lexer);
