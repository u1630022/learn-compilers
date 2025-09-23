#include "x86.h"
#include "ir.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEFAULT_CAPACITY 5
#define DEFAULT_EXPANSION 2

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

// instruction mnemonics
const struct x86_name movq  = {"mov",  'q', 2, FALSE};
const struct x86_name xorq  = {"xor",  'q', 2, TRUE};
const struct x86_name subq  = {"sub",  'q', 2, TRUE};
const struct x86_name leaq  = {"lea",  'q', 2, TRUE};
const struct x86_name addq  = {"add",  'q', 2, TRUE};
const struct x86_name cmpq  = {"cmp",  'q', 0, FALSE};
const struct x86_name imulq = {"imul", 'q', 2, TRUE};

const struct x86_name jmp  = {"jmp", 0, 0, FALSE};
const struct x86_name je   = {"je",  0, 0, FALSE};
const struct x86_name jne  = {"jne", 0, 0, FALSE};
const struct x86_name jl   = {"jl",  0, 0, FALSE};
const struct x86_name jle  = {"jle", 0, 0, FALSE};
const struct x86_name jg   = {"jg",  0, 0, FALSE};
const struct x86_name jge  = {"jge", 0, 0, FALSE};

const struct x86_name setz   = {"setz",  0, 1, FALSE};
const struct x86_name setne  = {"setne", 0, 1, FALSE};
const struct x86_name setl   = {"setl",  0, 1, FALSE};
const struct x86_name setle  = {"setle", 0, 1, FALSE};
const struct x86_name setg   = {"setg",  0, 1, FALSE};
const struct x86_name setge  = {"setge", 0, 1, FALSE};
const struct x86_name testq  = {"test", 'q', 0, FALSE};

const struct x86_name syscall  = {"syscall", 0, 0, FALSE};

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

const struct reg_names* gen_regs[14] = {&ax, &bx, &cx, &dx, &si, &di, &r8, &r9,
                                        &r10, &r11, &r12, &r13, &r14, &r15};

void write_assembly(struct program p) {
    FILE* f = fopen("assembly.s", "w");

    // Add the required start info
    fprintf(f, "\t.file\t\"assembly.cm\"\n");
    fprintf(f, "\t.data\n");
    fprintf(f, "format: .asciz \"result: %%d\\n\"\n");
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

    // print result call
    // TODO don't guess that the result is in rax !!!
    fprintf(f, "\tmovq\t%%rax, %%rsi\n");
    fprintf(f, "\tlea\tformat(%%rip), %%rdi\n");
    fprintf(f, "\txor\t%%eax, %%eax\n");
    fprintf(f, "\tcall\tprintf\n");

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
            inst.source = make_ssa(binst.reg_arg_2);
            inst.dest = make_ssa(binst.reg_arg_1);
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

struct instruction_id {
    int block_id;
    int block_offset;
};

struct int_set {
    int len;
    int capacity;
    int* values;
};

struct int_set new_int_set() {
    struct int_set s;
    s.len = 0;
    s.capacity = DEFAULT_CAPACITY;
    s.values = malloc(sizeof(int) * s.capacity);
    return s;
}

struct int_set clone_int_set(struct int_set s) {
    struct int_set c;
    c.len = s.len;
    c.capacity = s.len;
    c.values = malloc(sizeof(int) * c.capacity);
    for (int i = 0; i < s.len; i++) {
        c.values[i] = s.values[i];
    }
    return c;
}

int set_contains(struct int_set s, int v) {
    for (int i = 0; i < s.len; i++) {
        if (s.values[i] == v) {
            return TRUE;
        }
    }
    return FALSE;
}

void set_add(struct int_set* s, int v) {
    if (s->len >= s->capacity) {
        s->capacity = s->capacity * DEFAULT_EXPANSION;
        s->values = realloc(s->values, sizeof(int) * s->capacity);
    }


    if (set_contains(*s, v)) {
        return;
    }

    s->values[s->len++] = v;
}

void set_remove(struct int_set* s, int v) {
    int remove_idx = -1;
    for (int i = 0; i < s->len; i++) {
        if (s->values[i] == v) {
            remove_idx = i;
            break;
        }
    }

    if (remove_idx == -1) {
        return;
    }

    for (int i = remove_idx; i < s->len - 1; i++) {
        s->values[i] = s->values[i + 1];
    }

    s->len--;
}

void set_union(struct int_set source, struct int_set* destination) {
    int new_len_bound = source.len + destination->len;

    if (new_len_bound >= destination->capacity) {
        destination->capacity = new_len_bound * DEFAULT_EXPANSION;
        destination->values = realloc(destination->values, sizeof(int) * destination->capacity);
    }

    int idx = destination->len;
    for (int i = 0; i < source.len; i++) {
        if (! set_contains(*destination, source.values[i])) {
            destination->values[idx++] = source.values[i];
            destination->len++;
        }
    }
}

int set_eq(struct int_set s1, struct int_set s2) {
    if (s1.len != s2.len) {
        return FALSE;
    }

    for (int i = 0; i < s1.len; i++) {
        if (! set_contains(s2, s1.values[i])) {
            return FALSE;
        }
    }

    return TRUE;
}

void set_print(struct int_set s) {
    if (s.len == 0) {
        printf("{}");
        return;
    }

    printf("{ ");
    for (int i = 0; i < s.len - 1; i++) {
        printf("%d, ", s.values[i]);
    }
    printf("%d }", s.values[s.len - 1]);
}

struct liveness {
    struct instruction_id id;
    struct int_set live_vregs;
};

struct liveness_registry {
    int len;
    int capacity;
    struct liveness* values;
};

struct liveness_registry alive;

void init_liveness_reg() {
    alive.len = 0;
    alive.capacity = DEFAULT_CAPACITY;
    alive.values = malloc(sizeof(struct liveness) * alive.capacity);
}

struct liveness* get_liveness(struct instruction_id id) {
    for (int i = 0; i < alive.len; i++) {
        if (alive.values[i].id.block_id == id.block_id &&
            alive.values[i].id.block_offset == id.block_offset) {
            return &alive.values[i];
        }
    }

    return NULL;
}

// Returns TRUE if liveness was modified
int add_liveness(struct liveness live) {
    int oldIdx = -1;
    struct liveness* oldLive = get_liveness(live.id);
    if (oldLive != NULL) {
        int vregs_eq = set_eq(oldLive->live_vregs, live.live_vregs);
        free(oldLive->live_vregs.values);
        *oldLive = live;
        return !vregs_eq;
    }

    if (alive.len >= alive.capacity) {
        alive.capacity = alive.capacity * DEFAULT_EXPANSION;
        alive.values = realloc(alive.values, sizeof(struct liveness) * alive.capacity);
    }

    alive.values[alive.len++] = live;
    return TRUE;
}

// Returns TRUE if block liveness was changed
int compute_liveness_for_block(struct iblock_registry ireg, struct iblock b) {
    int bid = b.id;
    int changed = FALSE;
    struct int_set cur_live = new_int_set();
    for (int i = 0; i < b.num_successors; i++) {
        struct instruction_id iid = {*b.successor_ids, 0};
        struct liveness* live = get_liveness(iid);
        if (live != NULL) {
            set_union(live->live_vregs, &cur_live);
        }
    }

    for (int offset = b.len - 1; offset >= 0; offset--) {
        struct x86_instruction inst = b.instructions[offset];
        struct instruction_id iid = {bid, offset};

        if (inst.source.t != SSA && inst.dest.t != SSA) {
            // Maybe this doesn't even matter
            // struct liveness li = {iid, clone_int_set(cur_live)};
            // add_liveness(li);
            continue;
        }

        int defined_vreg  = -1;
        int used_vreg1    = -1;
        int used_vreg2    = -1;

        if (inst.name.mutates == 0 && inst.source.t == SSA) {
            used_vreg1 = inst.source.ssa_num;
        }
        if (inst.name.mutates == 0 && inst.dest.t == SSA) {
            used_vreg2 = inst.dest.ssa_num;
        }
        if (inst.name.mutates == 1 && inst.source.t == SSA) {
            defined_vreg = inst.source.ssa_num;
        }
        if (inst.name.mutates == 2 && inst.source.t == SSA) {
            used_vreg1 = inst.source.ssa_num;
        }
        if (inst.name.mutates == 2 && inst.dest.t == SSA) {
            defined_vreg = inst.dest.ssa_num;
            if (inst.name.read_mod) {
                used_vreg2 = inst.dest.ssa_num;
            }
        }

        if (defined_vreg != -1) {
            set_remove(&cur_live, defined_vreg);
        }
        if (used_vreg1 != -1) {
            set_add(&cur_live, used_vreg1);
        }
        if (used_vreg2 != -1) {
            set_add(&cur_live, used_vreg2);
        }

        struct liveness li = {iid, clone_int_set(cur_live)};
        changed |= add_liveness(li);

    }
    return changed;
}

void compute_liveness(struct iblock_registry ireg) {
    int iters = 0;
    while (TRUE) {
        // Blocks should aleady be in reverse post order, so we just go back to front
        int changed = FALSE;
        for (int block_idx = ireg.len - 1; block_idx >= 0; block_idx--) {
            struct iblock b = ireg.iblocks[block_idx];
            changed |= compute_liveness_for_block(ireg, b);
        }

        if (!changed || ++iters > 10) {
            break;
        }
    }
}

void dump_liveness() {
    printf("\nLiveness:\n");
    for (int i = 0; i < alive.len; i++) {
        struct liveness l = alive.values[i];
        printf("Block: %d\tOffset: %d\t", l.id.block_id, l.id.block_offset);
        set_print(l.live_vregs);
        printf("\n");
    }
}

struct gnode {
    int ssa_num;
    struct reg_names* assignment;
    int num_neighbours;
    int neighbour_capacity;
    struct gnode** neighbours;
};

struct reg_graph {
    int num_nodes;
    int capacity;
    struct gnode** nodes;
};

struct reg_graph graph;

void init_reg_graph() {
    graph.num_nodes = 0;
    graph.capacity = DEFAULT_CAPACITY;
    graph.nodes = malloc(sizeof(struct gnode *) * graph.capacity);
}

struct gnode * add_node(int ssa_num) {
    if (graph.num_nodes >= graph.capacity) {
        graph.capacity = graph.capacity * DEFAULT_EXPANSION;
        graph.nodes = realloc(graph.nodes, sizeof(struct gnode *) * graph.capacity);
    }

    struct gnode* n = malloc(sizeof(struct gnode));
    n->ssa_num = ssa_num;
    n->assignment = NULL; // no assignment
    n->num_neighbours = 0;
    n->neighbour_capacity = 2;
    n->neighbours = malloc(sizeof(struct gnode *) * n->neighbour_capacity);
    graph.nodes[graph.num_nodes++] = n;

    return n;
}

struct gnode * node_by_reg(int ssa_num) {
    for (int i = 0; i < graph.num_nodes; i++) {
        struct gnode* candidate = graph.nodes[i];
        if (candidate->ssa_num == ssa_num) {
            return candidate;
        }
    }

    return NULL;
}

void add_neighbour(struct gnode* from, struct gnode* to) {
    if (from == to) {
        printf("this should never happen\n");
        exit(1);
    }

    // Check if this edge already exists
    for (int i = 0; i < from->num_neighbours; i++) {
        if (from->neighbours[i] == to) {
            return;
        }
    }

    if (from->num_neighbours >= from->neighbour_capacity) {
        from->neighbour_capacity = from->neighbour_capacity * DEFAULT_EXPANSION;
        from->neighbours = realloc(from->neighbours, sizeof(struct gnode *) * from->neighbour_capacity);
    }
    from->neighbours[from->num_neighbours++] = to;

    if (to->num_neighbours >= to->neighbour_capacity) {
        to->neighbour_capacity = to->neighbour_capacity * DEFAULT_EXPANSION;
        to->neighbours = realloc(to->neighbours, sizeof(struct gnode *) * to->neighbour_capacity);
    }
    to->neighbours[to->num_neighbours++] = from;
}

void add_edge(int ssa1, int ssa2) {
    struct gnode* n1 = node_by_reg(ssa1);
    if (n1 == NULL) {
        n1 = add_node(ssa1);
    }
    struct gnode* n2 = node_by_reg(ssa2);
    if (n2 == NULL) {
        n2 = add_node(ssa2);
    }

    add_neighbour(n1, n2);
}

void add_edges(struct int_set s) {
    for (int i = 0; i < s.len - 1; i++) {
        for (int j = i + 1; j < s.len; j++) {
            int vreg1 = s.values[i];
            int vreg2 = s.values[j];
            add_edge(vreg1, vreg2);
        }
    }
}

void build_graph() {
    init_reg_graph();
    for (int i = 0; i < alive.len; i++) {
        struct liveness l = alive.values[i];
        add_edges(l.live_vregs);
    }
}

void print_degrees() {
    for (int i = 0; i < graph.num_nodes; i++) {
        struct gnode* n = graph.nodes[i];
        printf("Vreg %d\t| %d neighbours\t| colour: %s\n", n->ssa_num, n->num_neighbours, n->assignment->name64);
    }
}

void colour_helper(struct gnode* root) {
    if (root->assignment != NULL) {
        // This node has already been coloured
        return;
    }

    struct reg_names* neighbour_regs[14] = {NULL, NULL, NULL, NULL, NULL, NULL, NULL,
                                            NULL, NULL, NULL, NULL, NULL, NULL, NULL};

    for (int i = 0; i < root->num_neighbours; i++) {
        struct gnode* neighbour = root->neighbours[i];
        if (neighbour->assignment != NULL) {
            int placed = FALSE;
            for (int j = 0; j < 14; j++) {
                if (neighbour_regs[j] == neighbour->assignment) {
                    placed = TRUE;
                    break;
                }
                if (neighbour_regs[j] == NULL) {
                    placed = TRUE;
                    neighbour_regs[j] = neighbour->assignment;
                    break;
                }
            }
            if (!placed) {
                printf("Ran out of registers!!!\n");
                exit(1);
            }
        }
    }


    for (int i = 0; i < 14; i++) {
        const struct reg_names* candidate_reg = gen_regs[i];
        int isAvailable = TRUE;
        for (int j = 0; j < 14; j++) {
            if (neighbour_regs[j] == NULL) {
                break;
            }

            if (neighbour_regs[j] == candidate_reg) {
                isAvailable = FALSE;
                break;
            }
        }

        if (isAvailable) {
            root->assignment = candidate_reg;
            break;
        }
    }

    for (int i = 0; i < root->num_neighbours; i++) {
        struct gnode* neighbour = root->neighbours[i];
        colour_helper(neighbour);
    }
}

void colour() {
    for (int i = 0; i < graph.num_nodes; i++) {
        struct gnode* n = graph.nodes[i];
        if (n->assignment == NULL) {
            colour_helper(n);
        }
    }
}

struct reg_names* vreg_to_reg(int vreg) {
    for (int i = 0; i < graph.num_nodes; i++) {
        struct gnode* n = graph.nodes[i];
        if (n->ssa_num == vreg) {
            if (n->assignment == NULL) {
                printf("This should never happen (graph node has no colour)");
                exit(1);
            }
            return n->assignment;
        }
    }
    return &ax;
}

int isSetcc(struct x86_name name) {
    if (strcmp(name.name, setz.name) == 0) {
        return TRUE;
    }
    if (strcmp(name.name, setg.name) == 0) {
        return TRUE;
    }
    if (strcmp(name.name, setge.name) == 0) {
        return TRUE;
    }
    if (strcmp(name.name, setl.name) == 0) {
        return TRUE;
    }
    if (strcmp(name.name, setle.name) == 0) {
        return TRUE;
    }
    if (strcmp(name.name, setne.name) == 0) {
        return TRUE;
    }

    return FALSE;
}

void set_registers(struct iblock_registry ireg) {
    for (int i = 0; i < ireg.len; i++) {
        struct iblock* b = &ireg.iblocks[i];
        for (int j = 0; j < b->len; j++) {
            x86_t* instruction = &b->instructions[j];
            struct operand* s = &instruction->source;
            struct operand* d = &instruction->dest;

            if (s->t == SSA) {
                struct reg_names* reg = vreg_to_reg(s->ssa_num);
                if (isSetcc(instruction->name)) {
                    s->baseReg = reg->name8l;
                } else {
                    s->baseReg = reg->name64;
                }
                s->t = DIRECT_REG;
            }
            if (d->t == SSA) {
                d->baseReg = vreg_to_reg(d->ssa_num)->name64;
                d->t = DIRECT_REG;
            }
        }
    }
}

void delete_instruction(struct iblock* b, int idx) {
    for (int i = idx; i < b->len - 1; i++) {
        b->instructions[i] = b->instructions[i + 1];
    }

    b->len--;
}

void remove_movs(struct iblock_registry* ireg) {
    for (int i = 0; i < ireg->len; i++) {
        struct iblock* b = &ireg->iblocks[i];
        int idx = 0;
        while (idx < b->len) {
            x86_t* instruction = &b->instructions[idx];
            if (strcmp(instruction->name.name, "mov") == 0
                && instruction->source.t == DIRECT_REG
                && instruction->dest.t == DIRECT_REG
                && strcmp(instruction->source.baseReg, instruction->dest.baseReg) == 0) {
                delete_instruction(b, idx);
            } else {
                idx++;
            }
        }
    }
}
