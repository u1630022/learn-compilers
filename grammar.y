%code top {
    #include <stdio.h>
    #include <math.h>
    #include "lex.yy.h"
    #include "semantics.h"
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
    assignment ';'                  { $$ = $1; }
    | if                            { $$ = $1; }
    | for                           { $$ = $1; }
    | while                         { $$ = $1; }
    | expression ';'                { $$ = $1; }

assignment:
    TOK_IDENT '=' expression        { $$ = new_assignment($1, $3, NULL); }

if:
    TOK_IF '(' expression ')' block TOK_ELSE block
        { $$ = new_if($3, $5, $7, NULL); }


for:
    TOK_FOR '(' assignment ';' expression ';' assignment ')' block
        { $$ = new_for($3, $5, $7, $9, NULL); }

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
        build_symtab(root);
        dump_symtab();
        print_node(root);
    } else {
        printf("no complete statement parsed\n");
    }
}
