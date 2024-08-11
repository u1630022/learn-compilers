%{
    #include <stdio.h>
    #include "grammar.tab.h"

    void yyerror(char*);
%}

%option noyywrap

whitespace  [ \t\n]+
digit       [0-9]
nonzero     [1-9]
integer     {nonzero}{digit}*|0
alpha       [a-zA-Z]
alphanum    {alpha}|{digit}
ident       {alpha}{alphanum}*
string      \"([^\n"]|\\\")*\"
comment     \\\\.*?\n

%%

if          printf("lex const '%s'\n", yytext); return(TOK_IF);
else        printf("lex const '%s'\n", yytext); return(TOK_ELSE);
for         printf("lex const '%s'\n", yytext); return(TOK_FOR);
while       printf("lex const '%s'\n", yytext); return(TOK_WHILE);
true        printf("lex const '%s'\n", yytext); return(TOK_TRUE);
false       printf("lex const '%s'\n", yytext); return(TOK_FALSE);

"=="        printf("lex '%s'\n", yytext); return(TOK_EQ);
"!="        printf("lex '%s'\n", yytext); return(TOK_NEQ);
">="        printf("lex '%s'\n", yytext); return(TOK_GE);
">"         printf("lex '%s'\n", yytext); return(TOK_GT);
"<="        printf("lex '%s'\n", yytext); return(TOK_LE);
"<"         printf("lex '%s'\n", yytext); return(TOK_LT);
"="         return('=');
"+"         return('+');
"-"         return('-');
"*"         return('*');
"/"         return('/');
"%"         return('%');
"("         return('(');
")"         return(')');
"{"         return('{');
"}"         return('}');
";"         return(';');
"!"         return('!');

{ident}     printf("lex '%s'\n", yytext); return(TOK_IDENT);
{string}    printf("lex '%s'\n", yytext); return(TOK_STRING);
{integer}   printf("lex '%s'\n", yytext); return(TOK_INTEGER);
{comment}
{whitespace}
.           printf("Illegal input\n"); exit(1);

%%
