# Part 0. Introduction & Notation
## Part 0.1. Philosophy & Goals of Rivet

## Part 0.2. Grammar EBNF
```ebnf
program = { <module> }
module = { <stmt_var_decl> | <stmt_fun_decl> }

ident      = -<keyword> ('a'..'z' | 'A'..'Z' | '_') { 'a'..'z' | 'A'..'Z' | '0'..'9' | '_' }
lit_int    = ('0'..'9')+
lit_float  = <lit_int> '.' <lit_int>
keyword    = 'if' | 'else' | 'while' | 'for'

type_base  = 'i32' | 'u32' | 'i16' | 'u16' | 'i8' | 'u8' | 'f32' | 'f64' | 'void' | <ident>
type       = <type_base> { '*' | '[' <lit_int> ']' | '[' ']' }

expr       = <ident> | <lit_int> | <lit_float> | <lit_str> | fun_call | <uop> <expr> | <expr> <bop> <expr>
fun_decl   = <type> <ident> '(' [ <type> <ident> { ',' <type> <ident> } ] ')'
fun_call   = <ident> '(' [ <expr> { ',' <expr> } ] ')'

stmt_expr     = <expr> ';'
stmt_var_decl = <type> <ident> [ '=' <expr> ] ';'
stmt_fun_call = <fun_call> ';'
```

## Part 0.3. Errors classification


# Part 1. Lexical structure
## Part 1.1. Coding of source

## Part 1.2. Comments and token splitting

## Part 1.3. Keywords

## Part 1.4. Literals

## Part 1.5. Operators & splitters


# Part 2. Program structure
## Part 2.1. Module declaration

## Part 2.2. Import

## Part 2.3. Symbols visibility

## Part 2.4. Mangling & C ABI


# Part 3. Type system
## Part 3.1. Primitive types

## Part 3.2. Pointers

## Part 3.3. Arrays & slices

## Part 3.4. Structures, unions, enumerations

## Part 3.5. Rich enumerations

## Part 3.6. Type aliases


# Part 4. Methods, contracts, generics
## Part 4.1. Methods

## Part 4.2. Contracts

## Part 4.3. Contracts binding

## Part 4.4. Generics & Monomorphization


# Part 5. Variables, Memory, Scopes
## Part 5.1. Variable declaration

## Part 5.2. Scoping

## Part 5.3. Memory management


# Part 6. Expressions & Statements
## Part 6.1. Operator precedence

## Part 6.2. Arithmetic and carry

## Part 6.3. Control flow


# Part 7. Error Handling & Function footers
## Part 7.1. ```ensure```, unpacking of \<T, E\>

## part 7.2. Footer blocks
