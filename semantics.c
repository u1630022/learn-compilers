#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "semantics.h"

typedef struct {
    char* name;
    type_t type;
} symbol_t;

typedef struct symtab {
    int len;
    int capacity;
    symbol_t* symbols;
    struct symtab* prev_scope;
} symtab_t;

symtab_t* symtab;
const int DEFAULT_CAPCITY = 10;
const int EXPANSION_FACTOR = 2;

void init_symtab() {
    symtab = malloc(sizeof(symtab_t));
    symtab->symbols = malloc(sizeof(symbol_t) * DEFAULT_CAPCITY);
    symtab->capacity = DEFAULT_CAPCITY;
    symtab->len = 0;
}

void new_scope() {
    symtab_t* scope = malloc(sizeof(symtab_t));
    scope->symbols = malloc(sizeof(symbol_t) * DEFAULT_CAPCITY);
    scope->prev_scope = symtab;
    scope->len = 0;
    scope->capacity = DEFAULT_CAPCITY;
    symtab = scope;
}

void pop_scope() {
    symtab_t* head = symtab;
    symtab = symtab->prev_scope;
    free(head->symbols);
    free(head);
}

int symtab_depth() {
    int depth = 0;
    for (symtab_t* scope = symtab; scope != NULL; scope = scope->prev_scope) {
        depth++;
    }
    return depth;
}

symbol_t* find_symbol(char* name) {
    for (symtab_t* scope = symtab; scope != NULL; scope = scope->prev_scope) {
        for (int i = scope->len - 1; i >= 0; i--) {
            symbol_t* candidate = &scope->symbols[i];
            if (strcmp(candidate->name, name) == 0) {
                return candidate;
            }
        }
    }

    return NULL;
}

void dump_symtab() {
    int level = symtab_depth();
    for (symtab_t* scope = symtab; scope != NULL; scope = scope->prev_scope) {
        for (int i = 0; i < scope->len; i++) {
            symbol_t* sym = scope->symbols + i;
            printf("%s defined at level %d\n", sym->name, level);
        }
        level--;
    }
}

void add_symbol(char* name, type_t type) {
    if (symtab->len >= symtab->capacity) {
        symtab->capacity = symtab->capacity * EXPANSION_FACTOR;
        symtab->symbols = realloc(symtab->symbols, sizeof(symbol_t) * symtab->capacity);
    }

    char* name_copy = malloc(sizeof(char) * strlen(name) + 1);
    strcpy(name_copy, name);

    symbol_t* sym = &symtab->symbols[symtab->len];
    sym->name = name_copy;
    sym->type = type;

    symtab->len++;
}

type_t check_ast(astnode_t* node) {
    type_t t;
    switch (node->kind) {
        case LITERAL:
            return node->litkind;
        case EXPRESSION:
            if (node->op == NEG) {
                t = check_ast(node->children[0]);
                if (t != BOOLEAN) {
                    printf("Attempting to negate a non boolean\n");
                    exit(1);
                }
                return BOOLEAN;
            } else {
                // TODO handle typechecking for each op
                type_t left = check_ast(node->children[0]);
                type_t right = check_ast(node->children[1]);
                switch (node->op) {
                    case ADD:
                    case SUB:
                    case MUL:
                    case DIV:
                    case MOD:
                        if (left != INTEGER || right != INTEGER) {
                            printf("Cannot perform math operation on non-ints\n");
                            exit(1);
                        }
                        return INTEGER;
                    case GT:
                    case GE:
                    case LT:
                    case LE:
                        if (left != INTEGER || right != INTEGER) {
                            printf("Cannot perform math operation on non-ints\n");
                            exit(1);
                        }
                        return BOOLEAN;
                    case EQ:
                    case NEQ:
                        if (left != right) {
                            printf("Cannot compare expressions of different types\n");
                            exit(1);
                        }
                        return BOOLEAN;
                }
            }
            break;
        case DECLARATION:;
            astnode_t* ident = node->children[0];
            t = check_ast(node->children[1]);
            if (t != node->litkind) {
                printf("Declared type %d does not match given expression %d\n", t, node->litkind);
                exit(1);
            }
            add_symbol(ident->ref, node->litkind);
            break;
        case ASSIGNMENT:
            // TODO we should probably look up the type of the variable
            check_ast(node->children[1]);
            break;
        case WHILE:
            new_scope();
            t = check_ast(node->children[0]);
            if (t != BOOLEAN) {
                printf("Non boolean expression in while loop\n");
                exit(1);
            }
            check_ast(node->children[1]);
            pop_scope();
            break;
        case IF:
            t = check_ast(node->children[0]);
            if (t != BOOLEAN) {
                printf("Non boolean expression in if condition\n");
                exit(1);
            }
            new_scope();
            check_ast(node->children[1]);
            pop_scope();
            new_scope();
            check_ast(node->children[2]);
            pop_scope();
            break;
        case FOR:
            new_scope();
            check_ast(node->children[0]);
            t = check_ast(node->children[1]);
            if (t != BOOLEAN) {
                printf("Non boolean expression in for condition\n");
                exit(1);
            }
            check_ast(node->children[2]);
            check_ast(node->children[3]);
            pop_scope();
            break;
        case VAR:;
            symbol_t* sym = find_symbol(node->ref);
            if (sym == NULL) {
                printf("%s is used before it is defined\n", node->ref);
                exit(1);
            }
            return sym->type;
    }

    if (node->next != NULL) {
        check_ast(node->next);
    }

    return VOID;
}
