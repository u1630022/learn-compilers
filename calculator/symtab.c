#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "symtab.h"

int DEFAULT_CAPACITY = 10;
int GROWTH_FACTOR = 2;

struct sym_list *symtab;

struct sym_list* new_sym_list() {
    struct sym **syms = malloc(sizeof(struct sym *) * DEFAULT_CAPACITY);
    struct sym_list* sl = malloc(sizeof(struct sym_list));
    sl->capacity = DEFAULT_CAPACITY;
    sl->elems = 0;
    sl->syms = syms;
    return sl;
}

void add_sym(struct sym *s) {
    if (symtab->capacity <= symtab->elems) {
        int new_capacity = symtab->capacity * GROWTH_FACTOR;
        struct sym **new_syms = malloc(sizeof(struct sym *) * new_capacity);
        memcpy(new_syms, symtab->syms, symtab->elems * sizeof(struct sym *));
        symtab->capacity = new_capacity;
        symtab->syms = new_syms;
    }

    symtab->syms[symtab->elems++] = s;
};

struct sym* get_sym(char* name) {
    for (int i = 0; i < symtab->elems; i++) {
        if (strcmp(name, symtab->syms[i]->name) == 0) {
            return symtab->syms[i];
        }
    }

    return NULL;
};

struct sym* new_func(char* name, dfunc f) {
    struct sym *s = malloc(sizeof(struct sym));
    s->name = name;
    s->type = SYMFUNC;
    s->value.f = f;

    return s;
}

void symtab_init() {
    symtab = new_sym_list();
    add_sym(new_func("sin", sin));
    add_sym(new_func("cos", cos));
    add_sym(new_func("tan", tan));
    add_sym(new_func("asin", asin));
    add_sym(new_func("acos", acos));
    add_sym(new_func("atan", atan));
    add_sym(new_func("ln", log));
    add_sym(new_func("erf", erf));
}
