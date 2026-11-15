#include <stdio.h>
#include <lexer.h>

int main()
{
    compiler_context_t ctx;
    compiler_context_init(&ctx);

    lexer_t lexer;
    lexer_init(&lexer, &ctx, "hello 5 45.4 54 776.65");

    token_t tok = lexer_next_token(&lexer);

    for (size_t i = 0; i < ctx.errors.size; i++) {
        puts("error");
    }

    while (tok.type) {
        printf("%d, %s\n", tok.type, tok.val);
        tok = lexer_next_token(&lexer);
    }

    lexer_deinit(&lexer);
    compiler_context_deinit(&ctx);
}
