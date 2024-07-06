%{
    #include <stdio.h>
    #include <math.h>
    #include "symtab.h"
    #include "lex.h"
    int yylex();
    void yyerror(char const *);
%}

%define api.value.type union
%token <double> NUMBER
%token <struct sym *> VAR FUNC
%nterm <double> expression

%precedence '='
%left '-' '+'
%left '*' '/'
%precedence NEG
%right '^'

%%
prog:
    %empty
    | prog line

line:
    '\n'
    | expression '\n'   { printf("=> %.2f\n", $1);  }
    | error '\n'        { yyerrok;                  }

expression:
    NUMBER
    | '(' expression ')'        { $$ = $2; }
    | expression '+' expression { $$ = $1 + $3; }
    | expression '-' expression { $$ = $1 - $3; }
    | expression '*' expression { $$ = $1 * $3; }
    | expression '/' expression 
        { 
            if ($3 != 0) {
                $$ = $1 / $3; 
            } else {
                $$ = 0;
                fprintf(stderr, "%d.%d-%d.%d division by zero",
                        @3.first_line, @3.first_column,
                        @3.last_line, @3.last_column);
            }
        }
    | '-' expression %prec NEG  { $$ = -$2; }
    | expression '^' expression
        {
            $$ = pow ($1, $3);
        }
    | VAR '=' expression 
        { 
            $1->value.v = $3;
            $$ = $3;
        }
    | VAR                       { $$ = $1->value.v; }
    | FUNC '(' expression ')'   { $$ = $1->value.f($3); }
%%

void yyerror(char const * error) {
    fprintf(stderr, "%s\n", error);
}

int main() {
    symtab_init();
    yylloc.first_column = yylloc.last_column = 1;
    yylloc.first_line = yylloc.last_line = 1;
    yyparse();
}
