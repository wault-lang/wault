#include "internal.h"

ast_node_t *stmt_block(parser_t *parser)
{
    if (unlikely(parser->cur_tok.kind != TOK_LBRACE)) {
        return nullptr;
    }

    sct_arena_list_t block_children;
    sct_arena_list_init(&block_children, &parser->arena, sizeof(ast_node_t*));
    symtbl_t *block_symtbl = sct_arena_alloc(&parser->arena, sizeof(symtbl_t));
    sct_arena_hashmap_init(block_symtbl, &parser->arena, sizeof(symbol_info_t));
    sct_arena_list_insert(&parser->symbols_tbls, &block_symtbl, 0);

    parser_advance(parser);

    for (;;) {
        if (parser->cur_tok.kind == TOK_RBRACE) {
            parser_advance(parser);
            break;
        }
        ast_node_t *res_node;
        if (parser->cur_tok.kind == TOK_IDENT
         && get_base_type_from_tok(&parser->cur_tok)) {
            res_node = stmt_var_decl(parser);
        } else
        if (parser->cur_tok.kind == TOK_LBRACE) {
            res_node = stmt_block(parser);
        } else {
            res_node = stmt_expr(parser);
        }
        ensure(res_node);
        sct_arena_list_push(&block_children, &res_node);
    }

    sct_arena_list_erase(&parser->symbols_tbls, 0);

    return make_node_stmt_block(&parser->arena, block_symtbl, block_children);
}
