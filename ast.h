#ifndef AST_H
#define AST_H

enum astnodekind {
    LITERAL,
    ASSIGNMENT,
    DECLARATION,
    VAR,
    IF,
    FOR,
    WHILE,
    EXPRESSION
};

typedef enum {
    STRING,
    INTEGER,
    BOOLEAN,
    VOID
} type_t;

enum oper {
    ADD,
    SUB,
    MUL,
    DIV,
    MOD,
    GT,
    GE,
    LT,
    LE,
    EQ,
    NEQ,
    NEG
};

typedef struct astnode {
    struct astnode** children;
    struct astnode* next;
    enum astnodekind kind;
    enum oper op;
    type_t litkind;
    union {
        char* string;
        int integer;
    } value;
    char* ref;
} astnode_t;

void destroy(astnode_t*);
void print_node(astnode_t*);

astnode_t* new_int(int);
astnode_t* new_boolean(int);
astnode_t* new_string(char*);
astnode_t* new_ident(char*);
astnode_t* new_assignment(astnode_t*, astnode_t*, astnode_t*);
astnode_t* new_declaration(type_t, astnode_t*, astnode_t*, astnode_t*);

astnode_t* new_bin_expr(enum oper, astnode_t*, astnode_t*);
astnode_t* new_unary_expr(enum oper, astnode_t*);

astnode_t* new_if(astnode_t* cond, astnode_t* left, astnode_t* right, astnode_t* next);
astnode_t* new_for(astnode_t* init, astnode_t* cond, astnode_t* update, astnode_t* inner, astnode_t* next);
astnode_t* new_while(astnode_t* cond, astnode_t* inner, astnode_t* next);

#endif
