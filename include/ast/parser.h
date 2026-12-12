#pragma once

#include <common.h>
#include <lexer.h>
#include <ast/ast.h>
#include <SCT/arena_vector.h>

typedef struct {
    compiler_context_t *ctx;
    sct_arena_t         arena;
    lexer_t            *lexer;
    token_t             cur_tok;
    sct_arena_vector_t/* sct_arena_hashmap_t/ str -> ident_info / * */ symbols_tbls;
} parser_t;

void parser_init(parser_t *parser, compiler_context_t *ctx, lexer_t *lexer);

void parser_deinit(parser_t *parser);

ast_node_t *parser_parse(parser_t *parser);
