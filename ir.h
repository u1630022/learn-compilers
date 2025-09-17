#ifndef irh
#define irh

#include "ast.h"

enum command {
    COMMAND_ADD,
    COMMAND_SUB,
    COMMAND_MUL,
    COMMAND_DIV,
    COMMAND_MOD,
    COMMAND_MOV,
    COMMAND_BR,
    COMMAND_JMP,
    COMMAND_PHI,
    COMMAND_CMP,
    COMMAND_SETZ,
    COMMAND_SETNE,
    COMMAND_SETG,
    COMMAND_SETGE,
    COMMAND_SETL,
    COMMAND_SETLE,
    COMMAND_END,
};

typedef struct instruction {
    enum command cmd;
    int reg_out;
    int reg_arg_1;
    int reg_arg_2;
    int arg1_const;
    int arg2_const;
    int block_id_1;
    int block_id_2;
} instruction_t;

typedef struct basic_block {
    int id;
    int len;
    int capacity;
    instruction_t* instructions;
} basic_block_t;

struct block_registry {
    int len;
    int capacity;
    basic_block_t** blocks;
};

struct basic_blocks {
    basic_block_t** blocks;
    int len;
};

void init_block_registry();
void init_ident2reg_scope();
basic_block_t* new_block();
int new_reg();
basic_block_t* emit_ir(astnode_t*);
void postprocess_blocks();
void dump_blocks();
basic_block_t* block_by_id(int id);
struct basic_blocks block_sucessors(basic_block_t* block);
struct basic_blocks block_predecessors(basic_block_t* block);
void remove_phis();
struct block_registry* get_registry();

#endif
