#include "internal.h"

ast_type_kind_t get_base_type_from_tok(token_t *token)
{
    if (token->kind != TOK_IDENT) return false;
    if (!strcmp(token->val, "i32")) {
        return TYPE_I32;
    } else
    if (!strcmp(token->val, "u32")) {
        return TYPE_U32;
    } else
    if (!strcmp(token->val, "f32")) {
        return TYPE_F32;
    }
    return TYPE_NULL;
}