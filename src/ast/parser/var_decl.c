#include "internal.h"

ast_node_t *stmt_var_decl(parser_t *parser)
{
    if (unlikely(parser->cur_tok.kind != TOK_IDENT)) return nullptr;

    ast_type_kind_t base_type = get_base_type_from_tok(&parser->cur_tok);
    parser_advance(parser);

    ast_node_type_t type;
    ast_node_type_t *cur = &type;
    while (parser->cur_tok.kind != TOK_IDENT && parser->cur_tok.kind != TOK_NULL) {
        if (parser->cur_tok.kind == TOK_STAR) {
            cur->kind = TYPE_PTR;
            cur->ptr = (ast_node_type_ptr_t){
                .child = sct_arena_alloc(&parser->arena, sizeof(ast_node_type_t))
            };
            cur = cur->ptr.child;
            parser_advance(parser);
        } else {
            error(ERROR_UNEXPECTED_TOKEN, parser->cur_tok.line, parser->cur_tok.chpos);
            return nullptr;
        }
    }
    
    if (parser->cur_tok.kind != TOK_IDENT) {
        error(ERROR_EXPECTED_IDENT, parser->cur_tok.line, parser->cur_tok.chpos);
        return nullptr;
    }

    cur->kind = base_type;

    ast_node_t *type_node = make_node_type(&parser->arena, type);
    const char *name = sct_arena_strdup(&parser->arena, parser->cur_tok.val);
    ast_node_t *expr_node = nullptr;

    symtbl_t **symtbl = sct_arena_list_get(&parser->symbols_tbls, 0);
    sct_arena_hashmap_add(*symtbl, name, &(symbol_info_t){
        .kind = SYMBOL_VAR,
        .name = name,
        .qbe_name = nullptr,
        .var  = (symbol_var_t){
            .type = type_node,
        },
    });

    parser_advance(parser);
    if (parser->cur_tok.kind == TOK_SEMICOLON) {
        parser_advance(parser);
        expr_node = nullptr;
    } else if (parser->cur_tok.kind == TOK_EQ) {
        parser_advance(parser);
        expr_node = expr(parser);
        ensure(expr_node);
        if (parser->cur_tok.kind != TOK_SEMICOLON) {
            error(ERROR_EXPECTED_SEMICOLON, parser->cur_tok.line, parser->cur_tok.chpos);
        }
        parser_advance(parser);
    } else {
        error(ERROR_EXPECTED_EQ, parser->cur_tok.line, parser->cur_tok.chpos);
        return nullptr;
    }
    
    return make_node_stmt_var_decl(&parser->arena, type_node, name, expr_node);
}
