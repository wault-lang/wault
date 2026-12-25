#include <stdio.h>
#include <string.h>
#include <malloc.h>

#include <lexer.h>
#include <ast/parser.h>
#include <stdio.h>
#include <ast/ast.h>
#include <codegen/codegen.h>

typedef struct {
    char *infile;
    char *outfile;
} args_t;

static void print_version(void)
{
    printf("waultc dev-0.0.0\n");
}

static void print_usage(void)
{
    print_version();
    printf(
        "dev: Desvor\n"
        "usage:\n"
        "    waultc [flags] <input file>\n"
        "flags:\n"
        "    --help (-h)           - put this menu\n"
        "    --output (-o) <file>  - set output file (default: a.out)\n"
        "    --version (-v)        - print version\n"
    );
}

void args_parse(args_t *args, int argc, char **argv)
{
    *args = (args_t){0};
    args->outfile = "a";
    for (int i = 1; i < argc; i++) {
        if (argv[i][0] == '-') {
            if (!strcmp(argv[i], "-h") || !strcmp(argv[i], "--help")) {
                print_usage();
                exit(0);
            } else
            if (!strcmp(argv[i], "-v") || !strcmp(argv[i], "--version")) {
                print_version();
                exit(0);
            } else
            if (!strcmp(argv[i], "-o") || !strcmp(argv[i], "--output")) {
                args->outfile = argv[++i];
            }
        } else {
            args->infile = argv[i];
        }
    }
}

static void print_indent(int indent)
{
    for (int i = 0; i < indent; ++i) {
        printf(". ");
    }
}

static void print_type(const ast_node_type_t *t)
{
    switch (t->kind) {
        case TYPE_NULL: printf("null"); break;
        case TYPE_I64:  printf("i64");  break;
        case TYPE_U64:  printf("u64");  break;
        case TYPE_I32:  printf("i32");  break;
        case TYPE_U32:  printf("u32");  break;
        case TYPE_I16:  printf("i16");  break;
        case TYPE_U16:  printf("u16");  break;
        case TYPE_I8:   printf("i8");   break;
        case TYPE_U8:   printf("u8");   break;
        case TYPE_F32:  printf("f32");  break;
        case TYPE_F64:  printf("f64");  break;
        case TYPE_VOID: printf("void"); break;
        case TYPE_NAMED:
            puts(t->named.name);
            break;
        case TYPE_PTR:
            printf("ptr to ");
            print_type(t->ptr.child);
            break;
        case TYPE_ARR:
            printf("arr[%zu] of ", t->arr.size);
            print_type(t->arr.elem_type);
            break;
        case TYPE_SLICE:
            printf("slice of ");
            print_type(t->arr.elem_type);
            break;
    }
}

static void print_ast_recursive(const ast_node_t *node, int indent)
{
    print_indent(indent);

    if (!node) {
        printf("(null pointer)\n");
        return;
    }

    switch (node->kind) {
        case AST_NODE_NULL:
            printf("NULL\n");
            break;

        case AST_NODE_MODULE: {
            printf("MODULE (%zu):\n", node->module.children.size);
            size_t i = 0;
            sct_arena_foreach(&node->module.children) {
                ast_node_t *child = sct_arena_get_val(cur_pair, ast_node_t*);
                print_indent(indent);
                printf(" %llu:\n", i);
                print_ast_recursive(child, indent + 1);
                i++;
            }
        } break;

        case AST_NODE_EXPR:
            printf("EXPR:\n");
            print_ast_recursive(node->expr.expr, indent + 1);
            break;

        case AST_NODE_STMT_BLOCK: {
            printf("STMT BLOCK (%zu):\n", node->stmt_block.children.size);
            size_t i = 0;
            sct_arena_foreach(&node->stmt_block.children) {
                ast_node_t *child = sct_arena_get_val(cur_pair, ast_node_t*);
                print_indent(indent);
                printf(" %llu:\n", i);
                print_ast_recursive(child, indent + 1);
                i++;
            }
        } break;

        case AST_NODE_STMT_EXPR:
            printf("STMT EXPR:\n");
            print_ast_recursive((ast_node_t*)node->stmt_expr.expr, indent + 1);
            break;

        case AST_NODE_STMT_VAR_DECL:
            printf("STMT VAR DECL:\n");
            print_indent(indent + 1);
            printf("type: ");
            print_type(&node->stmt_var_decl.type->type);
            puts("");
            print_indent(indent + 1);
            printf("name: %s\n", node->stmt_var_decl.name);
            print_indent(indent + 1);
            printf("expr:\n");
            print_ast_recursive((ast_node_t*)node->stmt_var_decl.expr, indent + 1);
            break;

        case AST_NODE_LIT_INT:
            printf("LIT_INT: %td\n", node->lit_int.val);
            break;

        case AST_NODE_LIT_FLOAT:
            printf("LIT_FLOAT: %g\n", node->lit_float.val);
            break;

        case AST_NODE_IDENT:
            printf("IDENT: %s\n", node->ident.name);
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

        case AST_NODE_TYPE:
            break;
    }
}

void print_ast(const ast_node_t *node)
{
    print_ast_recursive(node, 0);
}

const char *error_text_tbl[] = {
    [ERROR_WRONG_CHAR]                    = "Invalid character",
    [ERROR_TOO_LONG_SYMBOL]               = "Symbol or identifier is too long",
    [ERROR_UNEXPECTED_END_OF_EXPRESSION]  = "Unexpected end of expression",
    [ERROR_EXPECTED_RPARENT]              = "Expected closing parenthesis ')'",
    [ERROR_WRONG_INT]                     = "Invalid integer literal",
    [ERROR_WRONG_FLOAT]                   = "Invalid floating-point literal",
    [ERROR_UNEXPECTED_TOKEN]              = "Unexpected token",
    [ERROR_EXPECTED_SEMICOLON]            = "Expected semicolon ';'",
    [ERROR_UNEXPECTED_AST_NODE_ON_EXPR]   = "Unexpected ast node in expr",
    [ERROR_UNEXPECTED_AST_NODE_ON_MODULE] = "Unexpected ast node in module",
    [ERROR_UNEXPECTED_AST_NODE_ON_BLOCK]  = "Unexpected ast node in block",
    [ERROR_CORRUPTED_TYPE_NODE]           = "Corrupted type node",
    [ERROR_UNDECLARED_SYMBOL]             = "Undeclared symbol",
};

int main(int argc, char **argv)
{
    args_t args;
    args_parse(&args, argc, argv);

    args.infile = "test.wt";
    args.outfile = "test";

    if (!args.infile) {
        puts("Error: Expected input file name");
        print_usage();
        return 1;
    }

    sct_string_t intext;
    sct_string_init(&intext);

    FILE *infile = fopen(args.infile, "r");
    if (!infile) {
        puts("Error: Cannot open input file");
        return 1;
    }
    char c = 0;
    while ((c = getc(infile)) != EOF) {
        sct_string_push(&intext, c);
    }
    fclose(infile);

    compiler_context_t ctx;
    compiler_context_init(&ctx);

    lexer_t lexer;
    lexer_init(&lexer, &ctx, intext.cstr);

    parser_t parser;
    parser_init(&parser, &ctx, &lexer);

    ast_node_t *ast_root = parser_parse(&parser);
    
    lexer_deinit(&lexer);

    for (size_t i = 0; i < ctx.errors.size; i++) {
        error_t *err = sct_vector_get(&ctx.errors, i);
        printf("error: %s:%llu:%llu %s\n", args.infile, err->line, err->chpos, error_text_tbl[err->type]);
    }
    if (ctx.errors.size) {
        return 1;
    }

    print_ast(ast_root);

    codegen_t codegen;
    codegen_init(&codegen, &ctx, ast_root);

    char *tmp_file_name = alloca(strlen(args.outfile) + 5);
    strcpy(tmp_file_name, args.outfile);
    strcat(tmp_file_name, ".tmp");

    codegen_gen(&codegen, tmp_file_name);

    for (size_t i = 0; i < ctx.errors.size; i++) {
        error_t *err = sct_vector_get(&ctx.errors, i);
        printf("error: %s:%llu:%llu %s\n", args.infile, err->line, err->chpos, error_text_tbl[err->type]);
    }
    if (ctx.errors.size) {
        return 1;
    }

    codegen_deinit(&codegen);

    parser_deinit(&parser);
    compiler_context_deinit(&ctx);
}
