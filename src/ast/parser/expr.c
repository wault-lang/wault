#include "internal.h"
#include <errno.h>

ast_node_t *stmt_expr(parser_t *parser)
{
    ast_node_t *res = expr(parser);
    ensure(res);
    if (parser->cur_tok.kind != TOK_SEMICOLON) {
        error(ERROR_EXPECTED_SEMICOLON, parser->cur_tok.line, parser->cur_tok.chpos);
    }
    parser_advance(parser);
    return make_node_stmt_expr(&parser->arena, res);
}

ast_node_t *expr(parser_t *parser)
{
    ast_node_t *result = term(parser);
    ensure(result);

    while (parser->cur_tok.kind == TOK_PLUS || parser->cur_tok.kind == TOK_MINUS) {
        token_kind_t op = parser->cur_tok.kind;
        parser_advance(parser);

        ast_node_t *right = term(parser);
        ensure(right);
        if (op == TOK_PLUS) {
            result = make_node_op_add(&parser->arena, result, right);
        } else {
            result = make_node_op_sub(&parser->arena, result, right);
        }
    }
    return make_node_expr(&parser->arena, result);
}

ast_node_t *term(parser_t *parser)
{
    ast_node_t *result = factor(parser);
    ensure(result);

    while (parser->cur_tok.kind == TOK_STAR || parser->cur_tok.kind == TOK_SLASH) {
        token_kind_t op = parser->cur_tok.kind;
        parser_advance(parser);

        ast_node_t *right = factor(parser);
        ensure(right);
        if (op == TOK_STAR) {
            result = make_node_op_mul(&parser->arena, result, right);
        } else {
            result = make_node_op_div(&parser->arena, result, right);
        }
    }
    return result;
}

ast_node_t *factor(parser_t *parser)
{
    token_t tok = parser->cur_tok;
    if (tok.kind == TOK_NULL) {
        error(ERROR_UNEXPECTED_END_OF_EXPRESSION, tok.line, tok.chpos);
    }

    if (tok.kind == TOK_LPAREN) {
        parser_advance(parser);
        ast_node_t *expr_node = expr(parser);
        ensure(expr_node);
        if (parser->cur_tok.kind != TOK_RPAREN) {
            error(ERROR_EXPECTED_RPARENT, parser->cur_tok.line, parser->cur_tok.chpos);
        }
        parser_advance(parser);
        return expr_node;
    }
    if (tok.kind == TOK_INT) {
        char *endptr;
        errno = 0;
        intmax_t val = strtoimax(tok.val, &endptr, 10);
        if (errno == ERANGE || endptr == tok.val) {
            error(ERROR_WRONG_INT, tok.line, tok.chpos);
        }
        parser_advance(parser);
        return make_node_lit_int(&parser->arena, val);
    }
    if (tok.kind == TOK_FLOAT) {
        char *endptr;
        errno = 0;
        double val = strtod(tok.val, &endptr);
        if (errno == ERANGE || endptr == tok.val) {
            error(ERROR_WRONG_FLOAT, tok.line, tok.chpos);
        }
        parser_advance(parser);
        return make_node_lit_float(&parser->arena, val);
    }
    if (tok.kind == TOK_IDENT) {
        const char *name = sct_arena_strdup(&parser->arena, tok.val);
        symbol_info_t *ident_info = parser_find_symbol(parser, name);
        if (!ident_info) {
            error(ERROR_UNDECLARED_SYMBOL, tok.line, tok.chpos);
        }
        parser_advance(parser);
        return make_node_ident(&parser->arena, name);
    }
    
    printf("%d\n", tok.kind);
    puts(tok.val);
    error(ERROR_UNEXPECTED_TOKEN, tok.line, tok.chpos);
}

