#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "grammar.tab.h"
#include "symtab.h"

int lex_ident(char);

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

    if (c == EOF) {
        return YYEOF;
    }

    if (!isalnum(c)) {
        return c;
    }

    if (isalpha(c)) {
        return lex_ident(c);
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

int lex_ident(char first) {
    int bufsize = 10;
    ptrdiff_t len = 0;
    char *buf = malloc(sizeof(char) * bufsize);
    buf[len++] = first;

    char c;
    while (isalpha(c = getchar())) {
        if (len >= bufsize - 1) {
            bufsize = bufsize * 2;
            buf = realloc(buf, sizeof(char) * bufsize);
        }

        buf[len++] = c;
    }
    buf[len] = '\0';
    ungetc(c, stdin);

    yylloc.last_column += len - 1;

    struct sym *s = get_sym(buf);
    if (s != NULL) {
        switch (s->type) {
        case SYMVAR:
            yylval.VAR = s;
            return VAR;
        case SYMFUNC:
            yylval.FUNC = s;
            return FUNC;
        }
    } else {
        struct sym *s = malloc(sizeof(struct sym));
        s->name = buf;
        s->type = SYMVAR;

        add_sym(s);

        yylval.VAR = s;
        return VAR;
    }
}
