#include <stdio.h>
#include <lexer.h>
#include <ast/parser.h>
#include <stdio.h>
#include <ast/ast.h>
#include <codegen/codegen.h>

static void print_indent(int indent)
{
    for (int i = 0; i < indent; ++i) {
        printf("  ");
    }
}

static void print_ast_recursive(const ast_node_t *node, int indent)
{
    print_indent(indent);

    if (!node) {
        printf("(null pointer)\n");
        return;
    }

    switch (node->type) {
        case AST_NODE_NULL:
            printf("NULL\n");
            break;

        case AST_NODE_MODULE:
            printf("MODULE (%zu):\n", node->module.children.size);
            size_t i = 0;
            sct_arena_foreach(&node->module.children) {
                ast_node_t *child = sct_arena_get_val(cur_pair, ast_node_t*);
                print_indent(indent);
                printf(" %llu:\n", i);
                print_ast_recursive(child, indent + 1);
                i++;
            }
            break;

        case AST_NODE_STMT_EXPR:
            printf("STMT EXPR:\n");
            print_ast_recursive(node->stmt_expr.expr, indent + 1);
            break;

        case AST_NODE_LIT_INT:
            printf("LIT_INT: %td\n", node->lit_int.val);
            break;

        case AST_NODE_LIT_FLOAT:
            printf("LIT_FLOAT: %g\n", node->lit_float.val);
            break;

        case AST_NODE_OP_ADD:
            printf("OP_ADD:\n");
            print_indent(indent);
            printf(" left:\n");
            print_ast_recursive(node->op_add.left, indent + 1);
            print_indent(indent);
            printf(" right:\n");
            print_ast_recursive(node->op_add.right, indent + 1);
            break;

        case AST_NODE_OP_SUB:
            printf("OP_SUB:\n");
            print_indent(indent);
            printf(" left:\n");
            print_ast_recursive(node->op_sub.left, indent + 1);
            print_indent(indent);
            printf(" right:\n");
            print_ast_recursive(node->op_sub.right, indent + 1);
            break;

        case AST_NODE_OP_MUL:
            printf("OP_MUL:\n");
            print_indent(indent);
            printf(" left:\n");
            print_ast_recursive(node->op_mul.left, indent + 1);
            print_indent(indent);
            printf(" right:\n");
            print_ast_recursive(node->op_mul.right, indent + 1);
            break;

        case AST_NODE_OP_DIV:
            printf("OP_DIV:\n");
            print_indent(indent);
            printf(" left:\n");
            print_ast_recursive(node->op_div.left, indent + 1);
            print_indent(indent);
            printf(" right:\n");
            print_ast_recursive(node->op_div.right, indent + 1);
            break;

        default:
            printf("UNKNOWN_NODE (%d)\n", node->type);
            break;
    }
}

void print_ast(const ast_node_t *node)
{
    print_ast_recursive(node, 0);
}

const char *error_text_tbl[] = {
    [ERROR_WRONG_CHAR]                   = "Invalid character",
    [ERROR_TOO_LONG_SYMBOL]              = "Symbol or identifier is too long",
    [ERROR_UNEXPECTED_END_OF_EXPRESSION] = "Unexpected end of expression",
    [ERROR_EXPECTED_RPARENT]             = "Expected closing parenthesis ')'",
    [ERROR_WRONG_INT]                    = "Invalid integer literal",
    [ERROR_WRONG_FLOAT]                  = "Invalid floating-point literal",
    [ERROR_UNEXPECTED_TOKEN]             = "Unexpected token",
    [ERROR_EXPECTED_SEMICOLON]           = "Expected semicolon ';'",
};

int main()
{
    compiler_context_t ctx;
    compiler_context_init(&ctx);

    lexer_t lexer;
    lexer_init(&lexer, &ctx, "4 + 5 * 2;");

    parser_t parser;
    parser_init(&parser, &ctx, &lexer);

    ast_node_t *ast_root = parser_parse(&parser);

    for (size_t i = 0; i < ctx.errors.size; i++) {
        error_t *err = sct_vector_get(&ctx.errors, i);
        printf("error: %s:%llu:%llu %s\n", "file.ext", err->line, err->chpos, error_text_tbl[err->type]);
    }
    if (ctx.errors.size) {
        return 1;
    }

    print_ast(ast_root);

    codegen_t codegen;
    codegen_init(&codegen, ast_root);
    codegen_gen(&codegen);
    codegen_deinit(&codegen);

    parser_deinit(&parser);
    lexer_deinit(&lexer);
    compiler_context_deinit(&ctx);
}
