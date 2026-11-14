#include <lexer.h>
#include <ctype.h>

void lexer_init(lexer_t *lexer, const char *_text)
{
    lexer->text = _text;
    lexer->pos = 0;
}

void lexer_deinit(lexer_t *lexer)
{
    (void)lexer;
}

typedef enum {
    LEXER_STATE_START,
    LEXER_STATE_IDENT,
    LEXER_STATE_INT,
    LEXER_STATE_FLOAT,
} state_t;

#define getc()  lexer->text[lexer->pos]
#define nextc() lexer->text[++lexer->pos]

token_t lexer_next_token(lexer_t *lexer)
{
    state_t state = LEXER_STATE_START;

    char c = getc();
    if (!c) {
        return (token_t){ .type = TOK_NULL };
    }

    token_t tok;
    
    size_t i = 0;
    for (;;) {
        switch (state) {
            case LEXER_STATE_START:
                if (isalpha(c) || c == '_') {
                    state = LEXER_STATE_IDENT;
                    lexer->buf[i++] = c;
                    c = nextc();
                } else
                if (isdigit(c)) {
                    state = LEXER_STATE_INT;
                    lexer->buf[i++] = c;
                    c = nextc();
                } else
                if (!c) {
                    return (token_t){ .type = TOK_NULL };
                } else {
                    c = nextc();
                }
            break;

            case LEXER_STATE_IDENT:
                if (isalnum(c) || c == '_') {
                    if (i > LEXER_MAX_SYMBOL_SIZE) {
                        return (token_t){ .type = TOK_NULL };
                    }
                    lexer->buf[i++] = c;
                    c = nextc();
                } else {
                    lexer->buf[i] = 0;
                    tok.type = TOK_IDENT;
                    snprintf(tok.val, LEXER_MAX_SYMBOL_SIZE, "%s", lexer->buf);
                    return tok;
                }
            break;

            case LEXER_STATE_INT:
                if (isdigit(c) || c == '_' || c == '.') {
                    if (i > LEXER_MAX_SYMBOL_SIZE) {
                        return (token_t){ .type = TOK_NULL };
                    }
                    lexer->buf[i++] = c;
                    if (c == '.') {
                        state = LEXER_STATE_FLOAT;
                    }
                    c = nextc();
                } else {
                    lexer->buf[i] = 0;
                    tok.type = TOK_INT;
                    snprintf(tok.val, LEXER_MAX_SYMBOL_SIZE, "%s", lexer->buf);
                    return tok;
                }
            break;

            case LEXER_STATE_FLOAT:
                if (isdigit(c) || c == '_') {
                    if (i > LEXER_MAX_SYMBOL_SIZE) {
                        return (token_t){ .type = TOK_NULL };
                    }
                    lexer->buf[i++] = c;
                    c = nextc();
                } else {
                    lexer->buf[i] = 0;
                    tok.type = TOK_FLOAT;
                    snprintf(tok.val, LEXER_MAX_SYMBOL_SIZE, "%s", lexer->buf);
                    return tok;
                }
            break;
        };
    }
}