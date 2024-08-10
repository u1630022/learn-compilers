typedef double (*dfunc)(double);

enum sym_type {
    SYMVAR,
    SYMFUNC
};

struct sym {
    char* name;
    enum sym_type type;
    union {
        double v;
        dfunc f;
    } value;
};

struct sym_list {
    int capacity;
    int elems;
    struct sym **syms;
};

void symtab_init();
void add_sym(struct sym *);
struct sym* get_sym(char*);
