#include <common.h>

void compiler_context_init(compiler_context_t *ctx)
{
    sct_vector_init(&ctx->errors, sizeof(error_t));
}

void compiler_context_deinit(compiler_context_t *ctx)
{
    sct_vector_deinit(&ctx->errors);
}

void push_error(compiler_context_t *ctx, error_type_t type, size_t line, size_t chpos)
{
    sct_vector_push(&ctx->errors, &(error_t){
        .type = type,
        .line = line,
        .chpos = chpos,
    });
}