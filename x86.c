#include "x86.h"
#include "ir.h"
#include <stdio.h>
#include <stdlib.h>

#define DEFAULT_CAPACITY 5
#define DEFAULT_EXPANSION 2

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

// instruction mnemonics
const struct x86_name movq  = {"mov",  'q'};
const struct x86_name xorq  = {"xor",  'q'};
const struct x86_name subq  = {"sub",  'q'};
const struct x86_name leaq  = {"lea",  'q'};
const struct x86_name addq  = {"add",  'q'};
const struct x86_name cmpq  = {"cmp",  'q'};
const struct x86_name imulq = {"imul", 'q'};

const struct x86_name jmp  = {"jmp", 0};
const struct x86_name je   = {"je",  0};
const struct x86_name jne  = {"jne", 0};
const struct x86_name jl   = {"jl",  0};
const struct x86_name jle  = {"jle", 0};
const struct x86_name jg   = {"jg",  0};
const struct x86_name jge  = {"jge", 0};

const struct x86_name setz   = {"setz",  0};
const struct x86_name setne  = {"setne", 0};
const struct x86_name setl   = {"setl",  0};
const struct x86_name setle  = {"setle", 0};
const struct x86_name setg   = {"setg",  0};
const struct x86_name setge  = {"setge", 0};
const struct x86_name testq  = {"test", 'q'};

const struct x86_name syscall  = {"syscall", 0};

// registers
const struct reg_names ax =  { "rax", "eax",  "ax",   "al",  "ah" };
const struct reg_names bx =  { "rbx", "ebx",  "bx",   "bl",  "bh" };
const struct reg_names cx =  { "rcx", "ebx",  "bx",   "bl",  "bh" };
const struct reg_names dx =  { "rdx", "edx",  "dx",   "dl",  "dh" };
const struct reg_names si =  { "rsi", "esi",  "si",   "sil",  NULL };
const struct reg_names di =  { "rdi", "edi",  "di",   "dil",  NULL };
const struct reg_names sp =  { "rsp", "esp",  "sp",   "spl",  NULL };
const struct reg_names bp =  { "rbp", "ebp",  "bp",   "bpl",  NULL };
const struct reg_names ip =  { "rip", "eip",  "ip",   NULL,   NULL };
const struct reg_names r8 =  { "r8",  "r8d",  "r8w",  "r8b",  NULL };
const struct reg_names r9 =  { "r9",  "r9d",  "r9w",  "r9b",  NULL };
const struct reg_names r10 = { "r10", "r10d", "r10w", "r10b", NULL };
const struct reg_names r11 = { "r11", "r11d", "r11w", "r11b", NULL };
const struct reg_names r12 = { "r12", "r12d", "r12w", "r12b", NULL };
const struct reg_names r13 = { "r13", "r13d", "r13w", "r13b", NULL };
const struct reg_names r14 = { "r14", "r14d", "r14w", "r14b", NULL };
const struct reg_names r15 = { "r15", "r15d", "r15w", "r15b", NULL };

void write_assembly(struct program p) {
    FILE* f = fopen("assembly.s", "w");

    // Add the required start info
    fprintf(f, "\t.file\t\"assembly.cm\"\n");
    fprintf(f, "\t.text\n");
    fprintf(f, "\t.globl\t_start\n");
    fprintf(f, "_start:\n");

    // Add instructions from program
    for (int i = 0; i < p.len; i++) {
        inst_or_label line = p.lines[i];
        if (! line.isInst) {
            char* label = line.u.label;
            fprintf(f, "%s:\n", label);
            continue;
        }

        x86_t inst = *line.u.instruction;

        fprintf(f, "\t%s", inst.name.name);
        if (inst.name.suffix != 0) {
            fprintf(f, "%c", inst.name.suffix);
        }
        fprintf(f, "\t");

        // source operand
        if (inst.source.t == IMMEDIATE) {
            fprintf(f, "$%d", inst.source.imm);
        }
        if (inst.source.t == DIRECT_REG) {
            fprintf(f, "%%%s", inst.source.baseReg);
        }
        if (inst.source.t == INDIRECT_REG) {
            if (inst.source.offset != 0) {
                fprintf(f, "%d", inst.source.offset);
            }
            if (inst.source.offsetLabel != NULL) {
                fprintf(f, "%s", inst.source.offsetLabel);
            }
            fprintf(f, "(%%%s)", inst.source.baseReg);
        }
        if (inst.source.t == SSA) {
            fprintf(f, "@%d", inst.source.ssa_num);
        }
        if (inst.source.t == LABEL) {
            fprintf(f, "%s", inst.source.label);
        }

        if (inst.dest.t != NONE) {
            fprintf(f, ", ");
        }

        // dest operand
        if (inst.dest.t == IMMEDIATE) {
            fprintf(f, "$%d", inst.dest.imm);
        }
        if (inst.dest.t == DIRECT_REG) {
            fprintf(f, "%%%s", inst.dest.baseReg);
        }
        if (inst.dest.t == INDIRECT_REG) {
            if (inst.dest.offset != 0) {
                fprintf(f, "%d", inst.dest.offset);
            }
            if (inst.dest.offsetLabel != NULL) {
                fprintf(f, "%s", inst.dest.offsetLabel);
            }
            fprintf(f, "(%%%s)", inst.dest.baseReg);
        }
        if (inst.dest.t == SSA) {
            fprintf(f, "@%d", inst.dest.ssa_num);
        }

        fprintf(f, "\n");
    }

    // Exit gracefully
    fprintf(f, "\tmovq\t$60, %%rax\n");
    fprintf(f, "\txorq\t%%rdi, %%rdi\n");
    fprintf(f, "\tsyscall\n");

    fclose(f);
}

struct operand make_ssa(int vreg) {
    struct operand op;
    op.t = SSA;
    op.ssa_num = vreg;
    return op;
}

struct operand make_imm(int val) {
    struct operand op;
    op.t = IMMEDIATE;
    op.imm = val;
    return op;
}

struct operand make_label(char* label) {
    struct operand op;
    op.t = LABEL;
    op.label = label;
    return op;
}

struct operand make_none() {
    struct operand op;
    op.t = NONE;
    return op;
}

char* label_from_id(int id) {
    char* l = malloc(sizeof(char) * 10);
    snprintf(l, 10, ".L%d", id);
    return l;
}

void append_x86(struct iblock* block, x86_t instruction) {
    if (block->len >= block->capacity) {
        block->capacity = block->capacity * DEFAULT_EXPANSION;
        block->instructions = realloc(block->instructions, sizeof(x86_t) * block->capacity);
    }
    block->instructions[block->len++] = instruction;
}

struct iblock select_instructions_for_block(basic_block_t* bb) {
    struct iblock ib;
    ib.id = bb->id;
    ib.instructions = malloc(sizeof(x86_t) * DEFAULT_CAPACITY);
    ib.capacity = DEFAULT_CAPACITY;
    ib.len = 0;

    // Compute successors and predecessors
    struct basic_blocks blocks;
    blocks = block_sucessors(bb);
    ib.num_successors = blocks.len;
    ib.successor_ids = malloc(sizeof(int) * ib.num_successors);
    for (int i = 0; i < blocks.len; i++) {
        ib.successor_ids[i] = blocks.blocks[i]->id;
    }
    blocks = block_predecessors(bb);
    ib.num_predeccesors = blocks.len;
    ib.predeccesors_ids = malloc(sizeof(int) * ib.num_predeccesors);
    for (int i = 0; i < blocks.len; i++) {
        ib.predeccesors_ids[i] = blocks.blocks[i]->id;
    }

    int bb_idx = 0;
    while (bb_idx < bb->len) {
        instruction_t binst = bb->instructions[bb_idx];
        x86_t inst;
        switch (binst.cmd) {
        case COMMAND_ADD:
            inst.name = movq;
            inst.source = make_ssa(binst.reg_arg_1);
            inst.dest = make_ssa(binst.reg_out);
            append_x86(&ib, inst);

            inst.name = addq;
            inst.source = make_ssa(binst.reg_arg_2);
            inst.dest = make_ssa(binst.reg_out);
            append_x86(&ib, inst);
            break;
        case COMMAND_SUB:
            inst.name = movq;
            inst.source = make_ssa(binst.reg_arg_1);
            inst.dest = make_ssa(binst.reg_out);
            append_x86(&ib, inst);

            // TODO double check if source or dest is being subtracted
            inst.name = subq;
            inst.source = make_ssa(binst.reg_arg_2);
            inst.dest = make_ssa(binst.reg_out);
            append_x86(&ib, inst);
            break;
        case COMMAND_MUL:
            inst.name = movq;
            inst.source = make_ssa(binst.reg_arg_1);
            inst.dest = make_ssa(binst.reg_out);
            append_x86(&ib, inst);

            inst.name = imulq;
            inst.source = make_ssa(binst.reg_arg_2);
            inst.dest = make_ssa(binst.reg_out);
            append_x86(&ib, inst);
            break;
        case COMMAND_DIV:
            printf("DIV not supported\n");
            exit(1);
            break;
        case COMMAND_MOD:
            printf("MOD not supported\n");
            exit(1);
            break;
        case COMMAND_MOV:
            inst.name = movq;
            if (binst.arg1_const) {
                inst.source = make_imm(binst.reg_arg_1);
            } else {
                inst.source = make_ssa(binst.reg_arg_1);
            }
            inst.dest = make_ssa(binst.reg_out);
            append_x86(&ib, inst);
            break;
        case COMMAND_BR:
            // if we hit a BR now, it is not preceded by a SETcc instruction
            // use TEST to set ZF
            inst.name = testq;
            inst.source = make_ssa(binst.reg_arg_1);
            inst.dest = make_ssa(binst.reg_arg_1);
            append_x86(&ib, inst);

            // Anything but 0 is true, so use jne
            inst.name = jne;
            inst.source = make_label(label_from_id(binst.block_id_1));
            inst.dest = make_none();
            append_x86(&ib, inst);

            // Jmp to the false branch
            inst.name = jmp;
            inst.source = make_label(label_from_id(binst.block_id_2));
            inst.dest = make_none();
            append_x86(&ib, inst);
            break;
        case COMMAND_JMP:
            inst.name = jmp;
            inst.source = make_label(label_from_id(binst.block_id_1));
            inst.dest = make_none();
            append_x86(&ib, inst);
            break;
        case COMMAND_PHI:
            printf("PHI not supported\n");
            exit(1);
            break;
        case COMMAND_CMP:
            inst.name = cmpq;
            inst.source = make_ssa(binst.reg_arg_1);
            inst.dest = make_ssa(binst.reg_arg_2);
            append_x86(&ib, inst);
            break;
        case COMMAND_SETZ:
            // check if next cmd is br
            if (bb->instructions[bb_idx + 1].cmd == COMMAND_BR) {
                instruction_t next_br = bb->instructions[bb_idx + 1];
                inst.name = je;
                inst.source = make_label(label_from_id(next_br.block_id_1));
                inst.dest = make_none();
                append_x86(&ib, inst);

                inst.name = jmp;
                inst.source = make_label(label_from_id(next_br.block_id_2));
                inst.dest = make_none();
                append_x86(&ib, inst);

                // skip the br command
                bb_idx++;
                break;
            }

            // fallback to setcc
            inst.name = setz;
            inst.source = make_ssa(binst.reg_out);
            inst.dest = make_none();
            append_x86(&ib, inst);
            break;
        case COMMAND_SETNE:
            // check if next cmd is br
            if (bb->instructions[bb_idx + 1].cmd == COMMAND_BR) {
                instruction_t next_br = bb->instructions[bb_idx + 1];
                inst.name = jne;
                inst.source = make_label(label_from_id(next_br.block_id_1));
                inst.dest = make_none();
                append_x86(&ib, inst);

                inst.name = jmp;
                inst.source = make_label(label_from_id(next_br.block_id_2));
                inst.dest = make_none();
                append_x86(&ib, inst);

                // skip the br command
                bb_idx++;
                break;
            }

            // fallback to setcc
            inst.name = setne;
            inst.source = make_ssa(binst.reg_out);
            inst.dest = make_none();
            append_x86(&ib, inst);
            break;
        case COMMAND_SETG:
            // check if next cmd is br
            if (bb->instructions[bb_idx + 1].cmd == COMMAND_BR) {
                instruction_t next_br = bb->instructions[bb_idx + 1];
                inst.name = jg;
                inst.source = make_label(label_from_id(next_br.block_id_1));
                inst.dest = make_none();
                append_x86(&ib, inst);

                inst.name = jmp;
                inst.source = make_label(label_from_id(next_br.block_id_2));
                inst.dest = make_none();
                append_x86(&ib, inst);

                // skip the br command
                bb_idx++;
                break;
            }

            // fallback to setcc
            inst.name = setg;
            inst.source = make_ssa(binst.reg_out);
            inst.dest = make_none();
            append_x86(&ib, inst);
            break;
        case COMMAND_SETGE:
            // check if next cmd is br
            if (bb->instructions[bb_idx + 1].cmd == COMMAND_BR) {
                instruction_t next_br = bb->instructions[bb_idx + 1];
                inst.name = jge;
                inst.source = make_label(label_from_id(next_br.block_id_1));
                inst.dest = make_none();
                append_x86(&ib, inst);

                inst.name = jmp;
                inst.source = make_label(label_from_id(next_br.block_id_2));
                inst.dest = make_none();
                append_x86(&ib, inst);

                // skip the br command
                bb_idx++;
                break;
            }

            // fallback to setcc
            inst.name = setge;
            inst.source = make_ssa(binst.reg_out);
            inst.dest = make_none();
            append_x86(&ib, inst);
            break;
        case COMMAND_SETL:
            // check if next cmd is br
            if (bb->instructions[bb_idx + 1].cmd == COMMAND_BR) {
                instruction_t next_br = bb->instructions[bb_idx + 1];
                inst.name = jl;
                inst.source = make_label(label_from_id(next_br.block_id_1));
                inst.dest = make_none();
                append_x86(&ib, inst);

                inst.name = jmp;
                inst.source = make_label(label_from_id(next_br.block_id_2));
                inst.dest = make_none();
                append_x86(&ib, inst);

                // skip the br command
                bb_idx++;
                break;
            }

            // fallback to setcc
            inst.name = setl;
            inst.source = make_ssa(binst.reg_out);
            inst.dest = make_none();
            append_x86(&ib, inst);
            break;
        case COMMAND_SETLE:
            // check if next cmd is br
            if (bb->instructions[bb_idx + 1].cmd == COMMAND_BR) {
                instruction_t next_br = bb->instructions[bb_idx + 1];
                inst.name = jle;
                inst.source = make_label(label_from_id(next_br.block_id_1));
                inst.dest = make_none();
                append_x86(&ib, inst);

                inst.name = jmp;
                inst.source = make_label(label_from_id(next_br.block_id_2));
                inst.dest = make_none();
                append_x86(&ib, inst);

                // skip the br command
                bb_idx++;
                break;
            }

            // fallback to setcc
            inst.name = setle;
            inst.source = make_ssa(binst.reg_out);
            inst.dest = make_none();
            append_x86(&ib, inst);
            break;
        case COMMAND_END:
            // TODO add some fancy stuff here
            break;
        }

        bb_idx++;
    }


    return ib;
}

struct iblock_registry* select_instructions(struct block_registry* breg) {
    struct iblock_registry* ireg = malloc(sizeof(struct iblock_registry));
    ireg->len = breg->len;
    ireg->iblocks = malloc(sizeof(struct iblock) * ireg->len);
    ireg->capacity = ireg->len;

    for (int i = 0; i < breg->len; i++) {
        ireg->iblocks[i] = select_instructions_for_block(breg->blocks[i]);
    }

    return ireg;
}

void add_line(struct program* p, inst_or_label line) {
    if (p->len >= p->capacity) {
        p->capacity = p->capacity * DEFAULT_EXPANSION;
        p->lines = realloc(p->lines, sizeof(x86_t) * p->capacity);
    }
    p->lines[p->len++] = line;
}

struct program build_program(struct iblock_registry* ireg) {
    struct program p;
    p.len = 0;
    p.capacity = DEFAULT_CAPACITY;
    p.lines = malloc(sizeof(inst_or_label) * DEFAULT_CAPACITY);

    for (int i = 0; i < ireg->len; i++) {
        struct iblock ib = ireg->iblocks[i];
        inst_or_label label;
        label.u.label = label_from_id(ib.id);
        label.isInst = FALSE;
        add_line(&p, label);

        for (int j = 0; j < ib.len; j++) {
            inst_or_label inst;
            inst.u.instruction = &ib.instructions[j];
            inst.isInst = TRUE;
            add_line(&p, inst);
        }
    }

    return p;
}
