#include <codegen/codegen.h>
#include "internal.h"

void format_val(expr_value_t val, char *buf, size_t size)
{
    switch (val.type) {
        case EXPR_VAL_NULL: break;
        case EXPR_VAL_TEMP:
            snprintf(buf, size, "%%t%llu", val.temp_id);
            break;
        case EXPR_VAL_LIT_INT:
            snprintf(buf, size, "%lld", val.lit_int);
            break;
        case EXPR_VAL_LIT_FLOAT:
            snprintf(buf, size, "d_%f", val.lit_float);
            break;
        case EXPR_VAL_GLOB:
            snprintf(buf, size, "$%s", val.glob_name);
            break;
    }
}

void codegen_init(codegen_t *cg, ast_node_t *ast_root)
{
    cg->ast_root = ast_root;
    sct_arena_init(&cg->arena);
    sct_string_init(&cg->qbe_globals);
    sct_string_init(&cg->qbe_code);
    sct_string_reserve(&cg->qbe_globals, 4 * 1024);
    sct_string_reserve(&cg->qbe_code, 64 * 1024);
    cg->glob_id = 0;
    cg->tmp_id = 0;
}

void codegen_deinit(codegen_t *cg)
{
    sct_arena_deinit(&cg->arena);
    sct_string_deinit(&cg->qbe_globals);
    sct_string_deinit(&cg->qbe_code);
}

void codegen_gen(codegen_t *cg)
{
    if (cg->ast_root->type == AST_NODE_MODULE) {
        gen_module(cg, cg->ast_root);
    }

    FILE *f = fopen("./a.tmp", "wb");
    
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