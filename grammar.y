%code top {
    #include <stdio.h>
    #include <math.h>
    #include "lex.yy.h"
    #include "semantics.h"
    #include "ir.h"
    #include "x86.h"
    void yyerror(char const *);
}

%code requires {
    #include "ast.h"
}

%code {
    astnode_t* root;
}


%define api.value.type {astnode_t *}
%token TOK_IF
%token TOK_ELSE
%token TOK_FOR
%token TOK_WHILE

%token TOK_TRUE
%token TOK_FALSE

%token TOK_EQ
%token TOK_NEQ
%token TOK_GE
%token TOK_GT
%token TOK_LE
%token TOK_LT

%token TOK_TYPE_INT
%token TOK_TYPE_BOOL
%token TOK_TYPE_STRING

%token TOK_IDENT
%token TOK_STRING
%token TOK_INTEGER

%precedence '='
%left TOK_EQ TOK_NEQ TOK_GE TOK_GT TOK_LE TOK_LT
%left '%'
%left '-' '+'
%left '*' '/'
%precedence '!'

%%
prog:
    %empty                          { $$ = NULL; }
    | prog statement
        {
            astnode_t* last_node = $1;
            if (last_node == NULL) {
                root = $2;
                $$ = $2;
            } else {
                while (last_node->next != NULL) {
                    last_node = last_node->next;
                }

                last_node->next = $2;
                root = $1;
                $$ = $1;
            }
        }

statement:
    assign_or_decl ';'              { $$ = $1; }
    | if                            { $$ = $1; }
    | for                           { $$ = $1; }
    | while                         { $$ = $1; }
    | expression ';'                { $$ = $1; }

declaration:
    TOK_TYPE_INT TOK_IDENT '=' expression
        {
            $$ = new_declaration(INTEGER, $2, $4, NULL);
        }
    | TOK_TYPE_BOOL TOK_IDENT '=' expression
        {
            $$ = new_declaration(BOOLEAN, $2, $4, NULL);
        }
    | TOK_TYPE_STRING TOK_IDENT '=' expression
        {
            $$ = new_declaration(STRING, $2, $4, NULL);
        }

assignment:
    TOK_IDENT '=' expression        { $$ = new_assignment($1, $3, NULL); }

if:
    TOK_IF '(' expression ')' block TOK_ELSE block
        { $$ = new_if($3, $5, $7, NULL); }


for:
    TOK_FOR '(' assign_or_decl ';' expression ';' assignment ')' block
        { $$ = new_for($3, $5, $7, $9, NULL); }

assign_or_decl:
    assignment                      { $$ = $1; }
    | declaration                   { $$ = $1; }

while:
    TOK_WHILE '(' expression ')' block
        { $$ = new_while($3, $5, NULL); }

block:
    '{' prog '}'                    { $$ = $2; }

expression:
    TOK_INTEGER                     { $$ = $1; }
    | TOK_STRING                    { $$ = $1; }
    | TOK_IDENT                     { $$ = $1; }
    | TOK_TRUE                      { $$ = $1; }
    | TOK_FALSE                     { $$ = $1; }
    | '(' expression ')'            { $$ = $2; }
    | expression '+' expression     { $$ = new_bin_expr(ADD, $1, $3); }
    | expression '-' expression     { $$ = new_bin_expr(SUB, $1, $3); }
    | expression '*' expression     { $$ = new_bin_expr(MUL, $1, $3); }
    | expression '/' expression     { $$ = new_bin_expr(DIV, $1, $3); }
    | expression '%' expression     { $$ = new_bin_expr(MOD, $1, $3); }
    | expression TOK_EQ expression  { $$ = new_bin_expr(EQ, $1, $3); }
    | expression TOK_NEQ expression { $$ = new_bin_expr(NEQ, $1, $3); }
    | expression TOK_GE expression  { $$ = new_bin_expr(GE, $1, $3); }
    | expression TOK_GT expression  { $$ = new_bin_expr(GT, $1, $3); }
    | expression TOK_LE expression  { $$ = new_bin_expr(LE, $1, $3); }
    | expression TOK_LT expression  { $$ = new_bin_expr(LT, $1, $3); }
    | '!' expression                { $$ = new_unary_expr(NEG, $2); }
%%

#include <stdlib.h>

void yyerror(char const * error) {
    fprintf(stderr, "%s\n", error);
}

int main() {
    yyparse();
    if (root != NULL) {
        init_symtab();
        check_ast(root);
        dump_symtab();
        print_node(root);

        init_block_registry();
        init_ident2reg_scope();
        emit_ir(root);
        postprocess_blocks();
        remove_phis();
        dump_blocks();

        struct iblock_registry* ireg = select_instructions(get_registry());
        init_liveness_reg();
        compute_liveness(*ireg);
        dump_liveness();

        build_graph();
        colour();
        print_degrees();
        set_registers(*ireg);
        remove_movs(ireg);
        write_assembly(build_program(ireg));
    } else {
        printf("no complete statement parsed\n");
    }
}
