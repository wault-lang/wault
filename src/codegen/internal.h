#include <codegen/codegen.h>

typedef enum {
    EXPR_VAL_NULL = 0,
    EXPR_VAL_TEMP,
    EXPR_VAL_LIT_INT,
    EXPR_VAL_LIT_FLOAT,
    EXPR_VAL_GLOB,
} expr_value_type_t;

typedef struct {
    expr_value_type_t type;
    union {
        size_t    temp_id;
        ptrdiff_t lit_int;
        double    lit_float;
        char     *glob_name;
    };
} expr_value_t;

void format_val(expr_value_t val, char *buf, size_t size);

void gen_module(codegen_t *cg, ast_node_t *node);

expr_value_t gen_expr(codegen_t *cg, ast_node_t *node);