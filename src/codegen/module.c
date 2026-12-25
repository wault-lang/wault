#include "internal.h"

#define error(T, L, C) push_error(cg->ctx, T, L, C); return

void gen_module(codegen_t *cg, ast_node_t *node)
{
    sct_arena_list_push(&cg->symbols_tbls, &node->module.symtbl);
    sct_arena_foreach(&node->module.children) {
        ast_node_t *child = sct_arena_get_val(cur_pair, ast_node_t*);
        switch (child->kind) {
            case AST_NODE_STMT_EXPR:
                gen_expr(cg, child);
                break;

            case AST_NODE_STMT_VAR_DECL:
                gen_var_decl(cg, child);
                break;

            case AST_NODE_STMT_BLOCK:
                gen_block(cg, child);
                break;

            default:
                puts("fdsdsg");
                error(ERROR_UNEXPECTED_AST_NODE_ON_MODULE, child->line, child->chpos);
        }
        sct_string_push(&cg->qbe_code, '\n');
    }
}