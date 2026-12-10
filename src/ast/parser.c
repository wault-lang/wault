#include <ast/parser.h>
#include <inttypes.h>

void parser_init(parser_t *parser, compiler_context_t *ctx, lexer_t *lexer)
{
    parser->ctx = ctx;
    sct_arena_init(&parser->arena);
    parser->lexer = lexer;
}

void parser_deinit(parser_t *parser)
{
    sct_arena_deinit(&parser->arena);
}

ast_node_t *expr(parser_t *parser);
ast_node_t *term(parser_t *parser);
ast_node_t *factor(parser_t *parser);

ast_node_t *expr_statement(parser_t *parser);

#define error(T, L, C) push_error(parser->ctx, T, L, C); return nullptr

static inline void parser_advance(parser_t *parser)
{
    parser->cur_tok = lexer_next_token(parser->lexer);
}

ast_node_t *parser_parse(parser_t *parser)
{
    parser_advance(parser);
    sct_arena_list_t module_children;
    sct_arena_list_init(&module_children, &parser->arena, sizeof(ast_node_t*));
    
    while (parser->cur_tok.kind) {
        ast_node_t *expr_node = expr_statement(parser);
        ensure(expr_node);
        sct_arena_list_push(&module_children, &expr_node);
    }
    ast_node_t *root = make_node_module(&parser->arena, module_children);;
    ensure(root);
    return root;
}

ast_node_t *expr_statement(parser_t *parser)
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
    error(ERROR_UNEXPECTED_TOKEN, tok.line, tok.chpos);
}
