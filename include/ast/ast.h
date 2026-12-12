#pragma once

#include <SCT/arena.h>
#include <SCT/arena_list.h>
#include <SCT/arena_hashmap.h>
#include <common.h>
#include <memory.h>

typedef enum {
    AST_NODE_NULL = 0,

    AST_NODE_MODULE,

    AST_NODE_TYPE,

    AST_NODE_LIT_INT,
    AST_NODE_LIT_FLOAT,

    AST_NODE_OP_ADD,
    AST_NODE_OP_SUB,
    AST_NODE_OP_MUL,
    AST_NODE_OP_DIV,

    AST_NODE_EXPR,

    AST_NODE_STMT_EXPR,
    AST_NODE_STMT_VAR_DECL,
} ast_node_kind_t;

typedef struct _ast_node ast_node_t;

typedef struct {

} symbol_info_t;

typedef sct_arena_hashmap_t/* str -> symbol_info_t */ symtbl_t;

typedef struct {
    sct_arena_list_t/* ast_node* */ children;
    symtbl_t                        symtbl;
} ast_node_module_t;
[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_module(sct_arena_t *arena, sct_arena_list_t/* ast_node* */ children);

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

typedef enum {
    TYPE_NULL = 0,
    TYPE_I32,
    TYPE_U32,
    TYPE_I16,
    TYPE_U16,
    TYPE_I8,
    TYPE_U8,
    TYPE_F32,
    TYPE_F64,
    TYPE_VOID,
    TYPE_NAMED,
    TYPE_PTR,
    TYPE_ARR,
    TYPE_SLICE,
} ast_type_kind_t;

typedef struct _ast_node_type ast_node_type_t;

typedef struct {
    const char *name;
} ast_node_type_named_t;

typedef struct {
    ast_node_type_t *child;
} ast_node_type_ptr_t;

typedef struct {
    ast_node_type_t *elem_type;
    size_t           size;
} ast_node_type_arr_t;

typedef struct {
    ast_node_type_t *elem_type;
} ast_node_type_slice_t;

typedef struct _ast_node_type {
    ast_type_kind_t kind;
    union {
        ast_node_type_ptr_t   ptr;
        ast_node_type_named_t named;
        ast_node_type_arr_t   arr;
        ast_node_type_slice_t slice;
    };
} ast_node_type_t;
[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_type(sct_arena_t *arena, ast_node_type_t t);

typedef struct {
    ast_node_t *expr;
} ast_node_expr_t;
[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_expr(sct_arena_t *arena, ast_node_t *expr);

typedef struct {
    ast_node_t *expr;
} ast_node_stmt_expr_t;
[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_stmt_expr(sct_arena_t *arena, ast_node_t *expr);

typedef struct {
    ast_node_t *type;
    const char *name;
    ast_node_t *expr;
} ast_node_stmt_var_decl_t;
[[nodiscard]] ATTRIBUTE_MALLOC
ast_node_t *make_node_stmt_var_decl(sct_arena_t *arena, ast_node_t *type, const char *name, ast_node_t *expr);

typedef struct _ast_node {
    ast_node_kind_t kind;
    union {
        ast_node_module_t        module;

        ast_node_type_t          type;

        ast_node_lit_int_t       lit_int;
        ast_node_lit_float_t     lit_float;

        ast_node_op_add_t        op_add;
        ast_node_op_sub_t        op_sub;
        ast_node_op_mul_t        op_mul;
        ast_node_op_div_t        op_div;

        ast_node_expr_t          expr;

        ast_node_stmt_expr_t     stmt_expr;
        ast_node_stmt_var_decl_t stmt_var_decl;
    };
    size_t line;
    size_t chpos;
} ast_node_t;
