#include "internal.h"

#define error(T, L, C) push_error(cg->ctx, T, L, C); return

#undef ensure
#define ensure(x) do {  \
    if (unlikely(!(x))) return;  \
} while (0)

void gen_var_decl(codegen_t *cg, ast_node_t *node)
{
    ensure(node);
    const char *qbe_type = get_qbe_type(node->stmt_var_decl.type);
    if (!qbe_type) {
        error(ERROR_CORRUPTED_TYPE_NODE, node->line, node->chpos);
    }

    const char *var_name = node->stmt_var_decl.name;
    size_t var_name_len = strlen(var_name) + 5;
    char *qbe_name = sct_arena_alloc(&cg->arena, var_name_len);
    snprintf(qbe_name, var_name_len, "%s.%zu", var_name, cg->tmp_id++);

    symbol_info_t *symbol = codegen_find_symbol(cg, node->stmt_var_decl.name);
    if (!symbol) {
        puts("gen_var_decl symbol not fined. what the fuck?");
        puts(node->stmt_var_decl.name);
        exit(1);
    }
    symbol->qbe_name = qbe_name;

    expr_value_t expr_val = gen_expr(cg, node->stmt_var_decl.expr);
    char expr_buf[CODEGEN_MAX_SYMBOL_SIZE];
    format_val(expr_val, expr_buf, CODEGEN_MAX_SYMBOL_SIZE);

    const char *copy_str = "";
    if (expr_val.kind == EXPR_VAL_LOC || expr_val.kind == EXPR_VAL_TEMP) {
        copy_str = "copy ";
    }

    sct_string_cat(&cg->qbe_code, "\t%%%s =%s %s%s\n", qbe_name, qbe_type, copy_str, expr_buf);
}