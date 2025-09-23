#ifndef x86
#define x86

#include "ir.h"

struct x86_name {
    char* name;
    char suffix;
    short mutates; // 1 for first reg 2 for second reg 0 for doesn't mutate
    short read_mod; // True if mutated field is also read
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
    LABEL,
    NONE,
    SSA,
};

struct operand {
    enum optype t;
    int imm;
    char* baseReg; // or direct reg
    char* indexReg;
    char* offsetLabel;
    char* label;
    int offset;
    int ssa_num; // if we're still in ssa form
};

typedef struct x86_instruction {
    struct x86_name name;
    struct operand source;
    struct operand dest;
} x86_t;

typedef struct {
    union {
        x86_t* instruction;
        char* label;
    } u;
    int isInst;
} inst_or_label;

struct program {
    inst_or_label* lines;
    int len;
    int capacity;
};

struct iblock {
    int id;
    int* successor_ids;
    int num_successors;
    int* predeccesors_ids;
    int num_predeccesors;
    x86_t* instructions;
    int len;
    int capacity;
};

struct iblock_registry {
    struct iblock* iblocks;
    int capacity;
    int len;
};

struct iblock_registry* select_instructions(struct block_registry*);
struct iblock* iblock_by_id(struct iblock_registry, int id);
struct program build_program(struct iblock_registry*);
void write_assembly(struct program);

void init_liveness_reg();
void compute_liveness(struct iblock_registry ireg);
void dump_liveness();

void build_graph();
void print_degrees();
void colour();

void set_registers(struct iblock_registry ireg);
void remove_movs(struct iblock_registry* ireg);

#endif
