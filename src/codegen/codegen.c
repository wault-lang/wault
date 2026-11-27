#include <codegen/codegen.h>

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
    
}