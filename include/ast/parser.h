#pragma once

#include <common.h>
#include <lexer.h>
#include <ast/ast.h>
#include <SCT/arena_list.h>

typedef struct {
    compiler_context_t *ctx;
    sct_arena_t         arena;
    lexer_t            *lexer;
    token_t             cur_tok;
    sct_arena_list_t/* symtbl_t* */ symbols_tbls;
} parser_t;

void parser_init(parser_t *parser, compiler_context_t *ctx, lexer_t *lexer);

void parser_deinit(parser_t *parser);

ast_node_t *parser_parse(parser_t *parser);
