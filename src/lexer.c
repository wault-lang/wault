#include <lexer.h>
#include <ctype.h>

void lexer_init(lexer_t *lexer, compiler_context_t *ctx, const char *_text)
{
    lexer->ctx = ctx;
    lexer->text = _text;
    lexer->pos = 0;
}

void lexer_deinit(lexer_t *lexer)
{
    (void)lexer;
}

inline char peek(lexer_t *lexer)
{
    return lexer->text[lexer->pos];
}

inline char next(lexer_t *lexer)
{
    return lexer->text[++lexer->pos];
}

#define error(T) push_error(lexer->ctx, T, lexer->line, lexer->chpos);

void read_digit_to_buf(lexer_t *lexer, char *c, char buf[LEXER_MAX_SYMBOL_SIZE], size_t *i)
{
    while (isdigit(*c) || *c == '_') {
        if (*i > LEXER_MAX_SYMBOL_SIZE) {
            error(ERROR_TOO_LONG_SYMBOL);
            while (isdigit(*c) || *c == '_') *c = next(lexer);
            break;
        }
        buf[(*i)++] = *c;
        *c = next(lexer);
    }
}

token_t lexer_next_token(lexer_t *lexer)
{
    char c = peek(lexer);
    if (!c) {
        return (token_t){ .type = TOK_NULL };
    }
    token_t tok;
    char buf[LEXER_MAX_SYMBOL_SIZE];
    while (c) {
        if (isalpha(c) || c == '_') {
            size_t i = 0;
            while (isalnum(c) || c == '_') {
                if (i > LEXER_MAX_SYMBOL_SIZE) {
                    error(ERROR_TOO_LONG_SYMBOL);
                    while (isalnum(c) || c == '_') c = next(lexer);
                    break;
                }
                buf[i++] = c;
                c = next(lexer);
            }
            buf[i] = 0;
            tok.type = TOK_IDENT;
            snprintf(tok.val, LEXER_MAX_SYMBOL_SIZE, "%s", buf);
            return tok;
        }
        if (isdigit(c)) {
            size_t i = 0;
            token_type_t tok_type = TOK_INT;
            read_digit_to_buf(lexer, &c, buf, &i);
            if (c == '.') {
                buf[i++] = c;
                c = next(lexer);
                read_digit_to_buf(lexer, &c, buf, &i);
                tok_type = TOK_FLOAT;
            }
            buf[i] = 0;
            tok.type = tok_type;
            snprintf(tok.val, LEXER_MAX_SYMBOL_SIZE, "%s", buf);
            return tok;
        }
        c = next(lexer);
    }
}