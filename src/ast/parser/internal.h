#pragma once

#include <ast/parser.h>
#include <inttypes.h>

#define error(T, L, C) push_error(parser->ctx, T, L, C); return nullptr

static inline void parser_advance(parser_t *parser)
{
    parser->cur_tok = lexer_next_token(parser->lexer);
}

ast_type_kind_t get_base_type_from_tok(token_t *token);

symbol_info_t *parser_find_symbol(parser_t *parser, const char *name);

ast_node_t *expr(parser_t *parser);
ast_node_t *term(parser_t *parser);
ast_node_t *factor(parser_t *parser);

ast_node_t *stmt_block(parser_t *parser);

ast_node_t *stmt_expr(parser_t *parser);

ast_node_t *stmt_var_decl(parser_t *parser);
