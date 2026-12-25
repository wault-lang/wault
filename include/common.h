#pragma once

#include <stdio.h>
#include <SCT/vector.h>

#if defined(__GNUC__) || defined(__clang__)
# define ATTRIBUTE_CONST     __attribute__((const))
# define ATTRIBUTE_MALLOC    __attribute__((malloc, returns_nonnull))
# define likely(x)           __builtin_expect(!!(x), 1)
# define unlikely(x)         __builtin_expect(!!(x), 0)
#elif defined(_MSC_VER)
# define ATTRIBUTE_CONST     __declspec(noalias)
# define ATTRIBUTE_MALLOC    __declspec(restrict)
# define likely(x)           (x)
# define unlikely(x)         (x)
#else
# define ATTRIBUTE_CONST
# define ATTRIBUTE_MALLOC
# define likely(x)           (x)
# define unlikely(x)         (x)
#endif

#define ensure(V) do {  \
    if (unlikely(!(V))) return 0;  \
} while (0)

typedef enum {
    ERROR_WRONG_CHAR,
    ERROR_TOO_LONG_SYMBOL,
    ERROR_UNEXPECTED_END_OF_EXPRESSION,
    ERROR_EXPECTED_RPARENT,
    ERROR_WRONG_INT,
    ERROR_WRONG_FLOAT,
    ERROR_UNEXPECTED_TOKEN,
    ERROR_EXPECTED_IDENT,
    ERROR_EXPECTED_SEMICOLON,
    ERROR_UNEXPECTED_AST_NODE_ON_EXPR,
    ERROR_UNEXPECTED_AST_NODE_ON_MODULE,
    ERROR_UNEXPECTED_AST_NODE_ON_BLOCK,
    ERROR_EXPECTED_EQ,
    ERROR_CORRUPTED_TYPE_NODE,
    ERROR_UNDECLARED_SYMBOL,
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