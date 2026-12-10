#include "internal.h"

void gen_module(codegen_t *cg, ast_node_t *node)
{
    sct_arena_foreach(&node->module.children) {
        ast_node_t *child = sct_arena_get_val(cur_pair, ast_node_t*);
        gen_expr(cg, child);
        sct_string_push(&cg->qbe_code, '\n');
    }
}