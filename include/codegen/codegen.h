#pragma once

#include <common.h>
#include <ast/parser.h>
#include <SCT/string.h>

constexpr size_t CODEGEN_MAX_SYMBOL_SIZE = LEXER_MAX_SYMBOL_SIZE + 2;

typedef struct {
    compiler_context_t *ctx;
    sct_arena_t         arena;
    ast_node_t         *ast_root;
    sct_string_t        qbe_globals;
    sct_string_t        qbe_code;
    size_t              glob_id;
    size_t              tmp_id;
} codegen_t;

void codegen_init(codegen_t *cg, compiler_context_t *ctx, ast_node_t *ast_root);

void codegen_deinit(codegen_t *cg);

void codegen_gen(codegen_t *cg, const char *tmp_file);
