#include "internal.h"

#define error(T, L, C) push_error(cg->ctx, T, L, C); return (expr_value_t){}

#undef ensure
#define ensure(x) do {  \
    if (unlikely(!(x))) return (expr_value_t){};  \
} while (0)

#define GEN_BOP(qbe_instr) \
    _gen_bop(cg, node, "\t%%t%llu =w " qbe_instr " %s, %s\n")

static inline expr_value_t _gen_bop(codegen_t *cg, ast_node_t *node, const char *fmt)
{
    expr_value_t left = gen_expr(cg, node->op_add.left);
    expr_value_t right = gen_expr(cg, node->op_add.right);

    char l_str[CODEGEN_MAX_SYMBOL_SIZE], r_str[CODEGEN_MAX_SYMBOL_SIZE];
    format_val(left, l_str, sizeof(l_str));
    format_val(right, r_str, sizeof(r_str));

    sct_string_cat(&cg->qbe_code, fmt, cg->tmp_id, l_str, r_str);

    return (expr_value_t){
        .type = EXPR_VAL_TEMP,
        .temp_id = cg->tmp_id++,
    };
}

expr_value_t gen_expr(codegen_t *cg, ast_node_t *node)
{
    ensure(node);
    if (node->kind == AST_NODE_STMT_EXPR) {
        node = node->stmt_expr.expr;
        ensure(node);
    }
    if (node->kind == AST_NODE_EXPR) {
        node = node->expr.expr;
        ensure(node);
    }

    switch (node->kind) {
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

        case AST_NODE_IDENT: {
            symbol_info_t *symbol = codegen_find_symbol(cg, node->ident.name);
            if (!symbol) {
                error(ERROR_UNDECLARED_SYMBOL, node->line, node->chpos);
            }
            return (expr_value_t){
                .type = EXPR_VAL_LOC,
                .loc_name = symbol->qbe_name,
            };
        } break;

        case AST_NODE_OP_ADD: return GEN_BOP("add"); break;
        case AST_NODE_OP_SUB: return GEN_BOP("sub"); break;
        case AST_NODE_OP_MUL: return GEN_BOP("mul"); break;
        case AST_NODE_OP_DIV: return GEN_BOP("div"); break;

        default:
            printf("ERROR_UNEXPECTED_AST_NODE_ON_EXPR: %d\n", node->kind);
            error(ERROR_UNEXPECTED_AST_NODE_ON_EXPR, node->line, node->chpos);
            break;
    }
    return (expr_value_t){};
}