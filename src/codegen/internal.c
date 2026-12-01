#include "internal.h"

void format_val(expr_value_t val, char *buf, size_t size)
{
    switch (val.type) {
        case EXPR_VAL_NULL:
            snprintf(buf, size, "val_is_has_null_type");
            break;
        case EXPR_VAL_TEMP:
            snprintf(buf, size, "%%t%llu", val.temp_id);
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