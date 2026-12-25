#include <codegen/codegen.h>

typedef enum {
    EXPR_VAL_NULL = 0,
    EXPR_VAL_TEMP,
    EXPR_VAL_LOC,
    EXPR_VAL_LIT_INT,
    EXPR_VAL_LIT_FLOAT,
    EXPR_VAL_GLOB,
} expr_value_kind_t;

typedef struct {
    expr_value_kind_t kind;
    union {
        size_t      temp_id;
        const char *loc_name;
        ptrdiff_t   lit_int;
        double      lit_float;
        const char *glob_name;
    };
} expr_value_t;

void format_val(expr_value_t val, char *buf, size_t size);

const char *get_qbe_type(ast_node_t *type_node);

void gen_module(codegen_t *cg, ast_node_t *node);

void gen_block(codegen_t *cg, ast_node_t *node);

expr_value_t gen_expr(codegen_t *cg, ast_node_t *node);

void gen_var_decl(codegen_t *cg, ast_node_t *node);

symbol_info_t *codegen_find_symbol(codegen_t *cg, const char *name);
