#include "internal.h"

ast_type_kind_t get_base_type_from_tok(token_t *token)
{
    if (token->kind != TOK_IDENT) return false;
    if (!strcmp(token->val, "i64")) {
        return TYPE_I64;
    } else
    if (!strcmp(token->val, "u64")) {
        return TYPE_U64;
    } else
    if (!strcmp(token->val, "i32")) {
        return TYPE_I32;
    } else
    if (!strcmp(token->val, "u32")) {
        return TYPE_U32;
    } else
    if (!strcmp(token->val, "f64")) {
        return TYPE_F64;
    } else
    if (!strcmp(token->val, "f32")) {
        return TYPE_F32;
    }
    return TYPE_NULL;
}

symbol_info_t *parser_find_symbol(parser_t *parser, const char *name)
{
    sct_arena_list_iter_t st_it;
    sct_arena_list_iter_init(&st_it, &parser->symbols_tbls);
    while (sct_arena_list_iter_next(&st_it)) {
        symtbl_t **symtbl = sct_arena_list_iter_value(&st_it);

        sct_arena_hashmap_iter_t it;
        sct_arena_hashmap_iter_init(&it, *symtbl);
        while (sct_arena_hashmap_iter_next(&it)) {
            if (!strcmp(name, sct_arena_hashmap_iter_key(&it))) {
                return sct_arena_hashmap_iter_value(&it);
            }
        }
    }
    return nullptr;
}
