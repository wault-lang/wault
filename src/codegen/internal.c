#include "internal.h"

void format_val(expr_value_t val, char *buf, size_t size)
{
    switch (val.kind) {
        case EXPR_VAL_NULL:
            snprintf(buf, size, "val_is_has_null_kind");
            break;
        case EXPR_VAL_TEMP:
            snprintf(buf, size, "%%t%llu", val.temp_id);
            break;
        case EXPR_VAL_LOC:
            snprintf(buf, size, "%%%s", val.loc_name);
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

const char *get_qbe_type(ast_node_t *type_node)
{
    if (unlikely(type_node->kind != AST_NODE_TYPE)) {
        return nullptr;
    }
    switch (type_node->type.kind) {
        case TYPE_I64:
            return "l";
        case TYPE_U64:
            return "l";
        case TYPE_I32:
            return "w";
        case TYPE_U32:
            return "w";
        case TYPE_F32:
            return "s";
        case TYPE_F64:
            return "d";

        case TYPE_PTR:
            return "l";
        case TYPE_ARR:
            return "l";
        
        case TYPE_NAMED:
            return type_node->type.named.name;

        default: break;
    }
    return nullptr;
}

symbol_info_t *codegen_find_symbol(codegen_t *cg, const char *name)
{
    sct_arena_list_iter_t st_it;
    sct_arena_list_iter_init(&st_it, &cg->symbols_tbls);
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
