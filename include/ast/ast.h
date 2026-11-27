#pragma once

#include <SCT/arena.h>
#include <SCT/arena_list.h>
#include <common.h>
#include <memory.h>

typedef enum {
    AST_NODE_NULL,

    AST_NODE_MODULE,

    AST_NODE_LIT_INT,
    AST_NODE_LIT_FLOAT,

    AST_NODE_OP_ADD,
    AST_NODE_OP_SUB,
    AST_NODE_OP_MUL,
    AST_NODE_OP_DIV,

    AST_NODE_STMT_EXPR,
} ast_node_type_t;

typedef struct _ast_node ast_node_t;

typedef struct {
    sct_arena_list_t/* ast_node* */ children;
} ast_node_module_t;
[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_module(sct_arena_t *arena, sct_arena_list_t/* ast_node* */ children);

typedef struct {
    ast_node_t *expr;
} ast_node_stmt_expr_t;
[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_stmt_expr(sct_arena_t *arena, ast_node_t *expr);

typedef struct {
    ptrdiff_t val;
} ast_node_lit_int_t;
[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_lit_int(sct_arena_t *arena, ptrdiff_t val);

typedef struct {
    double val;
} ast_node_lit_float_t;
[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_lit_float(sct_arena_t *arena, double val);

typedef struct {
    ast_node_t *left;
    ast_node_t *right;
} _ast_node_bop_t;

typedef _ast_node_bop_t ast_node_op_add_t;
ast_node_t *make_node_op_add(sct_arena_t *arena, ast_node_t *left, ast_node_t *right);

typedef _ast_node_bop_t ast_node_op_sub_t;
ast_node_t *make_node_op_sub(sct_arena_t *arena, ast_node_t *left, ast_node_t *right);

typedef _ast_node_bop_t ast_node_op_mul_t;
ast_node_t *make_node_op_mul(sct_arena_t *arena, ast_node_t *left, ast_node_t *right);

typedef _ast_node_bop_t ast_node_op_div_t;
ast_node_t *make_node_op_div(sct_arena_t *arena, ast_node_t *left, ast_node_t *right);

typedef struct _ast_node {
    ast_node_type_t type;
    union {
        ast_node_module_t    module;

        ast_node_lit_int_t   lit_int;
        ast_node_lit_float_t lit_float;

        ast_node_op_add_t    op_add;
        ast_node_op_sub_t    op_sub;
        ast_node_op_mul_t    op_mul;
        ast_node_op_div_t    op_div;

        ast_node_stmt_expr_t stmt_expr;
    };
} ast_node_t;
