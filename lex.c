#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "grammar.tab.h"
#include "symtab.h"

int yylex()
{
    // skip whitespace
    int c = getchar();
    while (c == ' ' || c == '\t') {
        ++yylloc.last_column;
        c = getchar();
    }
    
    // Reset location information
    yylloc.first_column = yylloc.last_column;
    yylloc.first_line = yylloc.last_line;
    ++yylloc.last_column;

    if (c == '\n') {
        yylloc.last_column = 1;
        ++yylloc.last_line;
        return c;
    }

    if (!isdigit(c)) {
        return c;
    }

    if (c == EOF) {
        return YYEOF;
    }

    // using scanf to get doubles
    ungetc(c, stdin);
    int chars;
    int num_tok = scanf("%lf%n", &yylval.NUMBER, &chars);
    if (num_tok == 0) {
        abort();
    }
    yylloc.last_column += chars - 1;

    return NUMBER;
}
