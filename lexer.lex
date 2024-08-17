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

if          return(TOK_IF);
else        return(TOK_ELSE);
for         return(TOK_FOR);
while       return(TOK_WHILE);
true        {
                yylval = new_boolean(1);
                return(TOK_TRUE);
            }
false       {
                yylval = new_boolean(0);
                return(TOK_FALSE);
            }

int         return(TOK_TYPE_INT);
bool        return(TOK_TYPE_BOOL);
string      return(TOK_TYPE_STRING);

"=="        return(TOK_EQ);
"!="        return(TOK_NEQ);
">="        return(TOK_GE);
">"         return(TOK_GT);
"<="        return(TOK_LE);
"<"         return(TOK_LT);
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

{ident}     {
                yylval = new_ident(yytext);
                return(TOK_IDENT);
            }
{string}    {
                yylval = new_string(yytext);
                return(TOK_STRING);
            }
{integer}   {
                int i = atoi(yytext);
                yylval = new_int(i);
                return(TOK_INTEGER);
            }
{comment}
{whitespace}
.           {
                printf("Illegal input\n");
                exit(1);
            }

%%
