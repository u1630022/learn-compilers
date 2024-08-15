#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "semantics.h"

typedef enum {
    TYPE_INT,
    TYPE_STRING,
    TYPE_BOOL
} type_t;

typedef struct {
    char* name;
    type_t type;
} symbol_t;

typedef struct {
    int len;
    int capacity;
    symbol_t* symbols;
} symtab_t;

symtab_t symtab;
const int DEFAULT_CAPCITY = 10;
const int EXPANSION_FACTOR = 2;

void init_symtab() {
    symtab.capacity = DEFAULT_CAPCITY;
    symtab.symbols = malloc(sizeof(symbol_t) * DEFAULT_CAPCITY);
    symtab.len = 0;
}

symbol_t* find_symbol(char* name) {
    for (int i = 0; i < symtab.len; i++) {
        symbol_t* candidate = &symtab.symbols[i];
        if (strcmp(candidate->name, name) == 0) {
            return candidate;
        }
    }

    return NULL;
}

void dump_symtab() {
    for (int i = 0; i < symtab.len; i++) {
        symbol_t* sym = symtab.symbols + i;
        printf("%s defined\n", sym->name);
    }
}

void add_symbol(char* name, type_t type) {
    if (symtab.len >= symtab.capacity) {
        symtab.capacity = symtab.capacity * EXPANSION_FACTOR;
        symtab.symbols = realloc(symtab.symbols, sizeof(symbol_t) * symtab.capacity);
    }

    char* name_copy = malloc(sizeof(char) * strlen(name) + 1);
    strcpy(name_copy, name);

    symbol_t* sym = &symtab.symbols[symtab.len];
    sym->name = name_copy;
    sym->type = type;

    symtab.len++;
}

void build_symtab(astnode_t* node) {
    switch (node->kind) {
        case LITERAL:
            break;
        case EXPRESSION:
            if (node->op == NEG) {
                build_symtab(node->children[0]);
            } else {
                build_symtab(node->children[0]);
                build_symtab(node->children[1]);
            }
            break;
        case ASSIGNMENT:;
            astnode_t* ident = node->children[0];
            build_symtab(node->children[1]);
            add_symbol(ident->ref, TYPE_INT); // TODO we need some typechecking here
            break;
        case WHILE:
            build_symtab(node->children[0]);
            build_symtab(node->children[1]);
            break;
        case IF:
            build_symtab(node->children[0]);
            build_symtab(node->children[1]);
            build_symtab(node->children[2]);
            break;
        case FOR:
            build_symtab(node->children[0]);
            build_symtab(node->children[1]);
            build_symtab(node->children[2]);
            build_symtab(node->children[3]);
            break;
        case VAR:;
            if (find_symbol(node->ref) == NULL) {
                printf("%s is used before it is defined\n", node->ref);
                exit(1);
            }
            break;
    }

    if (node->next != NULL) {
        build_symtab(node->next);
    }
}
