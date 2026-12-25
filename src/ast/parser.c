#include <ast/parser.h>
#include <inttypes.h>

#include "parser/internal.h"

void parser_init(parser_t *parser, compiler_context_t *ctx, lexer_t *lexer)
{
    parser->ctx = ctx;
    sct_arena_init(&parser->arena);
    parser->lexer = lexer;
    sct_arena_list_init(&parser->symbols_tbls, &parser->arena, sizeof(symtbl_t*));
}

void parser_deinit(parser_t *parser)
{
    sct_arena_deinit(&parser->arena);
}

ast_node_t *parser_parse(parser_t *parser)
{
    parser_advance(parser);
    sct_arena_list_t module_children;
    sct_arena_list_init(&module_children, &parser->arena, sizeof(ast_node_t*));
    symtbl_t *module_symtbl = sct_arena_alloc(&parser->arena, sizeof(symtbl_t));
    sct_arena_hashmap_init(module_symtbl, &parser->arena, sizeof(symbol_info_t));
    sct_arena_list_push(&parser->symbols_tbls, &module_symtbl);
    
    while (parser->cur_tok.kind) {
        ast_node_t *res_node;
        if (parser->cur_tok.kind == TOK_IDENT
         && get_base_type_from_tok(&parser->cur_tok)) {
            puts("its var decl");
            res_node = stmt_var_decl(parser);
        } else
        if (parser->cur_tok.kind == TOK_LBRACE) {
            puts("its block");
            res_node = stmt_block(parser);
        } else {
            puts("its expr");
            res_node = stmt_expr(parser);
        }
        ensure(res_node);
        sct_arena_list_push(&module_children, &res_node);
    }
    ast_node_t *root = make_node_module(&parser->arena, module_children, module_symtbl);
    ensure(root);
    return root;
}