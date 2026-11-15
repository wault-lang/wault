#pragma once

#include <stdio.h>
#include <SCT/vector.h>

#if defined(__GNUC__) || defined(__clang__)
# define ATTRIBUTE_CONST __attribute__((const))
# define likely(x)       __builtin_expect(!!(x), 1)
# define unlikely(x)     __builtin_expect(!!(x), 0)
#elif defined(_MSC_VER)
# define ATTRIBUTE_CONST __declspec(noalias)
# define likely(x)       (x)
# define unlikely(x)     (x)
#else
# define ATTRIBUTE_CONST
# define likely(x)       (x)
# define unlikely(x)     (x)
#endif


typedef enum {
    ERROR_WRONG_CHAR,
    ERROR_TOO_LONG_SYMBOL,
} error_type_t;

typedef struct {
    error_type_t type;
    size_t       line;
    size_t       chpos;
} error_t;

typedef struct {
    sct_vector_t errors;
} compiler_context_t;

void compiler_context_init(compiler_context_t *ctx);

void compiler_context_deinit(compiler_context_t *ctx);

void push_error(compiler_context_t *ctx, error_type_t type, size_t line, size_t chpos);