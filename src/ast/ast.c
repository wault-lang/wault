#include <ast/ast.h>

[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_module(sct_arena_t *arena, sct_arena_list_t children, symtbl_t *symtbl)
{
    return memcpy(
        sct_arena_alloc(arena, sizeof(ast_node_t)),
        &(ast_node_t){
            .kind = AST_NODE_MODULE,
            .module = (ast_node_module_t){
                .children = children,
                .symtbl = symtbl,
            },
        },
        sizeof(ast_node_t)
    );
}

[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_lit_int(sct_arena_t *arena, ptrdiff_t val)
{
    return memcpy(
        sct_arena_alloc(arena, sizeof(ast_node_t)),
        &(ast_node_t){
            .kind = AST_NODE_LIT_INT,
            .lit_int = (ast_node_lit_int_t){
                .val = val
            }
        },
        sizeof(ast_node_t)
    );
}

[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_lit_float(sct_arena_t *arena, double val)
{
    return memcpy(
        sct_arena_alloc(arena, sizeof(ast_node_t)),
        &(ast_node_t){
            .kind = AST_NODE_LIT_FLOAT,
            .lit_float = (ast_node_lit_float_t){
                .val = val
            }
        },
        sizeof(ast_node_t)
    );
}

[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_ident(sct_arena_t *arena, const char *name)
{
    return memcpy(
        sct_arena_alloc(arena, sizeof(ast_node_t)),
        &(ast_node_t){
            .kind = AST_NODE_IDENT,
            .ident = (ast_node_ident_t){
                .name = name,
            }
        },
        sizeof(ast_node_t)
    );
}

#define MAKE_NODE_BOP(Tn, Tp)  \
    return memcpy(  \
        sct_arena_alloc(arena, sizeof(ast_node_t)),  \
        &(ast_node_t){  \
            .kind = Tn,  \
            .op_##Tp = (ast_node_op_##Tp##_t){  \
                .left = left,  \
                .right = right,  \
            }  \
        },  \
        sizeof(ast_node_t)  \
    )

[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_op_add(sct_arena_t *arena, ast_node_t *left, ast_node_t *right)
{
    MAKE_NODE_BOP(AST_NODE_OP_ADD, add);
}

[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_op_sub(sct_arena_t *arena, ast_node_t *left, ast_node_t *right)
{
    MAKE_NODE_BOP(AST_NODE_OP_SUB, sub);
}

[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_op_mul(sct_arena_t *arena, ast_node_t *left, ast_node_t *right)
{
    MAKE_NODE_BOP(AST_NODE_OP_MUL, mul);
}

[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_op_div(sct_arena_t *arena, ast_node_t *left, ast_node_t *right)
{
    MAKE_NODE_BOP(AST_NODE_OP_DIV, div);
}

[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_type(sct_arena_t *arena, ast_node_type_t t)
{
    return memcpy(
        sct_arena_alloc(arena, sizeof(ast_node_t)),
        &(ast_node_t){
            .kind = AST_NODE_TYPE,
            .type = t,
        },
        sizeof(ast_node_t)
    );
}

[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_expr(sct_arena_t *arena, ast_node_t *expr)
{
    return memcpy(
        sct_arena_alloc(arena, sizeof(ast_node_t)),
        &(ast_node_t){
            .kind = AST_NODE_EXPR,
            .expr = (ast_node_expr_t){
                .expr = expr
            }
        },
        sizeof(ast_node_t)
    );
}

[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_stmt_block(sct_arena_t *arena, symtbl_t *symtbl, sct_arena_list_t children)
{
    return memcpy(
        sct_arena_alloc(arena, sizeof(ast_node_t)),
        &(ast_node_t){
            .kind = AST_NODE_STMT_BLOCK,
            .stmt_block = (ast_node_stmt_block_t){
                .children = children,
                .symtbl = symtbl,
            },
        },
        sizeof(ast_node_t)
    );
}

[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_stmt_expr(sct_arena_t *arena, ast_node_t *expr)
{
    return memcpy(
        sct_arena_alloc(arena, sizeof(ast_node_t)),
        &(ast_node_t){
            .kind = AST_NODE_STMT_EXPR,
            .stmt_expr = (ast_node_stmt_expr_t){
                .expr = expr
            }
        },
        sizeof(ast_node_t)
    );
}

[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_stmt_var_decl(sct_arena_t *arena, ast_node_t *type, const char *name, ast_node_t *expr)
{
    return memcpy(
        sct_arena_alloc(arena, sizeof(ast_node_t)),
        &(ast_node_t){
            .kind = AST_NODE_STMT_VAR_DECL,
            .stmt_var_decl = (ast_node_stmt_var_decl_t){
                .type = type,
                .name = name,
                .expr = expr,
            }
        },
        sizeof(ast_node_t)
    );
}
