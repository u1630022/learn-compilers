#include "x86.h"
#include <stdio.h>
#include <stdlib.h>

// instruction mnemonics
const struct x86_name movq = {"mov", 'q'};
const struct x86_name xorq = {"xor", 'q'};
const struct x86_name subq = {"sub", 'q'};
const struct x86_name leaq = {"lea", 'q'};
const struct x86_name addq = {"lea", 'q'};
const struct x86_name cmpq = {"cmp", 'q'};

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

// Example instruction
x86_t mov_rax_rbx = {
    movq,
    {DIRECT_REG, 0, ax.name64, NULL, NULL, 0, 0},
    {DIRECT_REG, 0, bx.name64, NULL, NULL, 0, 0},
};

void write_assembly(struct program p) {
    FILE* f = fopen("assembly.s", "w");

    // Add the required start info
    fprintf(f, "\t.file\t\"assembly.cm\"\n");
    fprintf(f, "\t.text\n");
    fprintf(f, "\t.globl\t_start\n");
    fprintf(f, "_start:\n");

    // Add instructions from program
    for (int i = 0; i < p.len; i++) {
        x86_t inst = p.instructions[i];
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

        fprintf(f, ", ");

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

        fprintf(f, "\n");
    }

    // Exit gracefully
    fprintf(f, "\tmovq\t$60, %%rax\n");
    fprintf(f, "\txorq\t%%rdi, %%rdi\n");
    fprintf(f, "\tsyscall\n");
}

int main(int argc, char** argv) {
    struct program p;
    x86_t* instructions = malloc(sizeof(x86_t) * 1);
    instructions[0] = mov_rax_rbx;
    p.instructions = instructions;
    p.len = 1;
    p.capacity = 1;

    write_assembly(p);
}
