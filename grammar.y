%code top {
    #include <stdio.h>
    #include <math.h>
    #include "lex.yy.h"
    void yyerror(char const *);
}

%code requires {
    #include "ast.h"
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
    %empty
    | prog statement

statement:
    assignment ';'
    | if
    | for
    | while
    | expression ';'

assignment:
    TOK_IDENT '=' expression        { printf("Assignment\n"); }

if:
    TOK_IF '(' expression ')' block TOK_ELSE block
        { printf("If\n"); }


for:
    TOK_FOR '(' assignment ';' expression ';' assignment ')' block
        { printf("For\n"); }

while:
    TOK_WHILE '(' expression ')' block

block:
    '{' prog '}'                    { printf("Block\n"); }

expression:
    TOK_INTEGER                     { printf("Expression: int\n"); }
    | TOK_STRING                    { printf("Expression: string\n"); }
    | TOK_IDENT                     { printf("Expression: ident\n"); }
    | TOK_TRUE                      { printf("Expression: true\n"); }
    | TOK_FALSE                     { printf("Expression: false\n"); }
    | '(' expression ')'            { printf("Expression: brackets\n"); }
    | expression '+' expression     { printf("Expression: add\n"); }
    | expression '-' expression     { printf("Expression: sub\n"); }
    | expression '*' expression     { printf("Expression: mul\n"); }
    | expression '/' expression     { printf("Expression: div\n"); }
    | expression '%' expression     { printf("Expression: mod\n"); }
    | expression TOK_EQ expression  { printf("Expression: eq\n"); }
    | expression TOK_NEQ expression { printf("Expression: neq\n"); }
    | expression TOK_GE expression  { printf("Expression: ge\n"); }
    | expression TOK_GT expression  { printf("Expression: gt\n"); }
    | expression TOK_LE expression  { printf("Expression: le\n"); }
    | expression TOK_LT expression  { printf("Expression: lt\n"); }
    | '!' expression                { printf("Expression: neg\n"); }
%%

#include <stdlib.h>

void yyerror(char const * error) {
    fprintf(stderr, "%s\n", error);
}

int main() {
    yyparse();
}
