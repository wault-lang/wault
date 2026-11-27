#include "internal.h"

#undef ensure
#define ensure(x) do {  \
    if (unlikely(!(x))) return (expr_value_t){};  \
} while (0)

expr_value_t gen_expr(codegen_t *cg, ast_node_t *node)
{
    ensure(node);
    if (node->type == AST_NODE_STMT_EXPR) {
        node = node->stmt_expr.expr;
        ensure(node);
    }

    switch (node->type) {
        case AST_NODE_LIT_INT:
            return (expr_value_t){
                .type = EXPR_VAL_LIT_INT,
                .lit_int = node->lit_int.val,
            };
            break;

        case AST_NODE_LIT_FLOAT:
            return (expr_value_t){
                .type = EXPR_VAL_LIT_FLOAT,
                .lit_float = node->lit_float.val,
            };
            break;

        case AST_NODE_OP_ADD:
            expr_value_t left = gen_expr(cg, node->op_add.left);
            expr_value_t right = gen_expr(cg, node->op_add.right);

            char l_str[CODEGEN_MAX_SYMBOL_SIZE], r_str[CODEGEN_MAX_SYMBOL_SIZE];
            format_val(left, l_str, sizeof(l_str));
            format_val(right, r_str, sizeof(r_str));

            sct_string_cat(&cg->qbe_code, "\t%%t%llu =w add %s, %s\n", cg->tmp_id, l_str, r_str);

            return (expr_value_t){
                .type = EXPR_VAL_TEMP,
                .temp_id = cg->tmp_id++,
            };
            break;

        default: return (expr_value_t){};
    }
}