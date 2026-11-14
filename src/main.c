#include <stdio.h>
#include <lexer.h>

int main()
{
    lexer_t lexer;
    lexer_init(&lexer, "hello 5 45.4 54 776.65");

    token_t tok = lexer_next_token(&lexer);
    while (tok.type) {
        printf("%d, %s\n", tok.type, tok.val);
        tok = lexer_next_token(&lexer);
    }
}
