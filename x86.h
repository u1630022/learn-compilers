#ifndef x86
#define x86

struct x86_name {
    char* name;
    char suffix;
};

struct reg_names {
    char* name64;
    char* name32;
    char* name16;
    char* name8l;
    char* name8h;
};

enum optype {
    IMMEDIATE,
    DIRECT_REG,
    INDIRECT_REG,
    SSA,
};

struct operand {
    enum optype t;
    int imm;
    char* baseReg; // or direct reg
    char* indexReg;
    char* offsetLabel;
    int offset;
    int ssa_num; // if we're still in ssa form
};

typedef struct x86_instruction {
    struct x86_name name;
    struct operand source;
    struct operand dest;
} x86_t;

struct program {
    x86_t* instructions;
    int len;
    int capacity;
};

void write_assembly(struct program);

#endif
