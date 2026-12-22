#include <codegen/codegen.h>
#include "internal.h"

void codegen_init(codegen_t *cg, compiler_context_t *ctx, ast_node_t *ast_root)
{
    cg->ctx = ctx;
    cg->ast_root = ast_root;
    sct_arena_init(&cg->arena);
    sct_string_init(&cg->qbe_globals);
    sct_string_init(&cg->qbe_code);
    sct_string_reserve(&cg->qbe_globals, 4 * 1024);
    sct_string_reserve(&cg->qbe_code, 64 * 1024);
    cg->glob_id = 0;
    cg->tmp_id = 0;
    sct_arena_list_init(&cg->symbols_tbls, &cg->arena, sizeof(symbol_info_t*));
}

void codegen_deinit(codegen_t *cg)
{
    sct_arena_deinit(&cg->arena);
    sct_string_deinit(&cg->qbe_globals);
    sct_string_deinit(&cg->qbe_code);
}

void codegen_gen(codegen_t *cg, const char *tmp_file)
{
    if (cg->ast_root->kind == AST_NODE_MODULE) {
        sct_arena_list_push(&cg->symbols_tbls, &cg->ast_root->module.symtbl);
        gen_module(cg, cg->ast_root);
    }

    FILE *f = fopen(tmp_file, "wb");
    
    setvbuf(f, nullptr, _IOFBF, 128 * 1024);

    bool ok = true;
    size_t g_size = sct_string_size(&cg->qbe_globals);
    size_t c_size = sct_string_size(&cg->qbe_code);

    if (g_size > 0) {
        if (fwrite(cg->qbe_globals.cstr, 1, g_size, f) != g_size) ok = false;
        if (ok && fputc('\n', f) == EOF) ok = false;
    }
    if (ok && c_size > 0) {
        if (fwrite(cg->qbe_code.cstr, 1, c_size, f) != c_size) ok = false;
    }

    fflush(f);
    fclose(f);
}