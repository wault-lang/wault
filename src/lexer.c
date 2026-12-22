#include <lexer.h>
#include <ctype.h>

char *tok_kind_name[] = {
    [TOK_NULL]      = "null",
    [TOK_IDENT]     = "ident",
    [TOK_INT]       = "int lit",
    [TOK_FLOAT]     = "float lit",
    [TOK_PLUS]      = "plus",
    [TOK_MINUS]     = "minus",
    [TOK_STAR]      = "star",
    [TOK_SLASH]     = "slash",
    [TOK_EQ]        = "eq",
    [TOK_LPAREN]    = "lparen",
    [TOK_RPAREN]    = "rparen",
    [TOK_LBRACKET]  = "lbracket",
    [TOK_RBRACKET]  = "rbracket",
    [TOK_LBRACE]    = "lbrace",
    [TOK_RBRACE]    = "rbrace",
    [TOK_SEMICOLON] = "semicolon",
};

void lexer_init(lexer_t *lexer, compiler_context_t *ctx, const char *_text)
{
    lexer->ctx   = ctx;
    lexer->text  = _text;
    lexer->pos   = 0;
    lexer->line  = 1;
    lexer->chpos = 1;
}

void lexer_deinit(lexer_t *lexer)
{
    (void)lexer;
}

static inline char peek(lexer_t *lexer)
{
    return lexer->text[lexer->pos];
}

static inline char next(lexer_t *lexer)
{
    char current = lexer->text[lexer->pos];
    if (!current) {
        return '\0';
    }

    if (current == '\n') {
        lexer->line++;
        lexer->chpos = 1;
    } else {
        lexer->chpos++;
    }

    return lexer->text[++lexer->pos];
}

#define error(T) push_error(lexer->ctx, T, lexer->line, lexer->chpos)

static void read_digit_to_buf(lexer_t *lexer, char *c, char buf[LEXER_MAX_SYMBOL_SIZE], size_t *i)
{
    while (isdigit((unsigned char)*c) || *c == '_') {
        if (*i >= LEXER_MAX_SYMBOL_SIZE - 1) {
            error(ERROR_TOO_LONG_SYMBOL);
            while (isdigit((unsigned char)*c) || *c == '_') {
                *c = next(lexer);
            }
            break;
        }
        buf[(*i)++] = *c;
        *c = next(lexer);
    }
}

#define lex_single_char_tok(C, T) do { \
    if (c == C) { \
        next(lexer); \
        return (token_t){ .kind = T, .val = { C, '\0' }, .line = start_line, .chpos = start_chpos }; \
    } \
} while (0)

token_t lexer_next_token(lexer_t *lexer)
{
    char c = peek(lexer);
    token_t tok = {0};
    char buf[LEXER_MAX_SYMBOL_SIZE];

    while (c) {
        size_t start_line  = lexer->line;
        size_t start_chpos = lexer->chpos;

        if (isalpha((unsigned char)c) || c == '_') {
            size_t i = 0;
            while (isalnum((unsigned char)c) || c == '_') {
                if (i >= LEXER_MAX_SYMBOL_SIZE - 1) {
                    error(ERROR_TOO_LONG_SYMBOL);
                    while (isalnum((unsigned char)c) || c == '_') {
                        c = next(lexer);
                    }
                    break;
                }
                buf[i++] = c;
                c = next(lexer);
            }
            buf[i] = '\0';
            tok.kind  = TOK_IDENT;
            tok.line  = start_line;
            tok.chpos = start_chpos;
            snprintf(tok.val, LEXER_MAX_SYMBOL_SIZE, "%s", buf);
            return tok;
        }

        if (isdigit((unsigned char)c)) {
            size_t i = 0;
            token_kind_t tok_kind = TOK_INT;
            read_digit_to_buf(lexer, &c, buf, &i);

            if (c == '.') {
                if (i < LEXER_MAX_SYMBOL_SIZE - 1) {
                    buf[i++] = c;
                }
                c = next(lexer);
                read_digit_to_buf(lexer, &c, buf, &i);
                tok_kind = TOK_FLOAT;
            }

            buf[i] = '\0';
            tok.kind  = tok_kind;
            tok.line  = start_line;
            tok.chpos = start_chpos;
            snprintf(tok.val, LEXER_MAX_SYMBOL_SIZE, "%s", buf);
            return tok;
        }

        lex_single_char_tok('+', TOK_PLUS);
        lex_single_char_tok('-', TOK_MINUS);
        lex_single_char_tok('*', TOK_STAR);
        lex_single_char_tok('/', TOK_SLASH);
        lex_single_char_tok('=', TOK_EQ);
        lex_single_char_tok('(', TOK_LPAREN);
        lex_single_char_tok(')', TOK_RPAREN);
        lex_single_char_tok('[', TOK_LBRACKET);
        lex_single_char_tok(']', TOK_RBRACKET);
        lex_single_char_tok('{', TOK_LBRACE);
        lex_single_char_tok('}', TOK_RBRACE);
        lex_single_char_tok(';', TOK_SEMICOLON);

        c = next(lexer);
    }

    return (token_t){
        .kind  = TOK_NULL,
        .line  = lexer->line,
        .chpos = lexer->chpos
    };
}
