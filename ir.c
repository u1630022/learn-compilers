#define TRUE 1
#define FALSE 0

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "ir.h"

int DEFAULT_CAPACITY = 5;
int DEFAULT_EXPANSION = 2;

int reg_counter = 1;
struct block_registry* registry;

int new_reg() {
    return reg_counter++;
}

void init_block_registry() {
    registry = malloc(sizeof(struct block_registry));
    registry->len = 0;
    registry->capacity = DEFAULT_CAPACITY;
    registry->blocks = malloc(sizeof(basic_block_t*) * DEFAULT_CAPACITY);
}

void dump_blocks() {
    basic_block_t* block;
    instruction_t inst;
    for (int i = 0; i < registry->len; i++) {
        block = registry->blocks[i];
        printf("block: %d\n", block->id);
        for (int j = 0; j < block->len; j++) {
            inst = block->instructions[j];
            printf("\t");
            if (inst.reg_out != 0) {
                printf("@%d =\t", inst.reg_out);
            }
            switch (inst.cmd) {
                case COMMAND_ADD:
                printf("ADD\t");
                break;
                case COMMAND_SUB:
                printf("SUB\t");
                break;
                case COMMAND_MUL:
                printf("MUL\t");
                break;
                case COMMAND_DIV:
                printf("DIV\t");
                break;
                case COMMAND_MOD:
                printf("MOD\t");
                break;
                case COMMAND_MOV:
                printf("MOV\t");
                break;
                case COMMAND_BR:
                printf("\tBR \t");
                break;
                case COMMAND_JMP:
                printf("\tJMP\t");
                break;
                case COMMAND_PHI:
                printf("PHI\t");
                printf("[@%d !%d] ", inst.reg_arg_1, inst.block_id_1);
                printf("[@%d !%d]\n", inst.reg_arg_2, inst.block_id_2);
                continue; // Funny hack
                case COMMAND_CMP:
                printf("\tCMP\t");
                break;
                case COMMAND_SETZ:
                printf("SETZ\t");
                break;
                case COMMAND_SETNE:
                printf("SETNE\t");
                break;
                case COMMAND_SETG:
                printf("SETG\t");
                break;
                case COMMAND_SETGE:
                printf("SETGE\t");
                break;
                case COMMAND_SETL:
                printf("SETL\t");
                break;
                case COMMAND_SETLE:
                printf("SETLE\t");
                break;
                case COMMAND_END:
                printf("\tEND\t");
                break;
            }
            if (inst.arg1_const) {
                printf("#%d ", inst.reg_arg_1);
            } else {
                if (inst.reg_arg_1 != 0) {
                    printf("@%d ", inst.reg_arg_1);
                }
            }
            if (inst.arg2_const) {
                printf("#%d", inst.reg_arg_2);
            } else {
                if (inst.reg_arg_2 != 0) {
                    printf("@%d", inst.reg_arg_2);
                }
            }
            if (inst.block_id_1 != 0) {
                printf("!%d ", inst.block_id_1);
            }
            if (inst.block_id_2 != 0) {
                printf("!%d", inst.block_id_2);
            }
            printf("\n");
        }
    }
}

basic_block_t* new_block() {
    basic_block_t* block = calloc(1, sizeof(basic_block_t));
    block->id = registry->len + 1;
    block->len = 0;
    block->capacity = DEFAULT_CAPACITY;
    block->instructions = calloc(DEFAULT_CAPACITY, sizeof(instruction_t));

    if (registry->len >= registry->capacity) {
        registry->capacity = registry->capacity * DEFAULT_EXPANSION;
        registry->blocks = realloc(registry->blocks, sizeof(basic_block_t*) * registry->capacity);
    }
    registry->blocks[registry->len] = block;
    registry->len++;

    return block;
}

instruction_t* append_cmd(basic_block_t* block, enum command cmd, int id1, int id2, int arg1_const, int arg2_const) {
    if (block->len >= block->capacity) {
        block->capacity = block->capacity * DEFAULT_EXPANSION;
        block->instructions = realloc(block->instructions, sizeof(instruction_t) * block->capacity);
    }
    instruction_t* inst = &block->instructions[block->len++];

    if (cmd == COMMAND_BR || cmd == COMMAND_JMP) {
        inst->cmd = cmd;
        inst->block_id_1 = id1;
        inst->block_id_2 = id2;
        return inst;
    }

    inst->cmd = cmd;
    inst->reg_out = new_reg();
    inst->arg1_const = arg1_const;
    inst->reg_arg_1 = id1;
    inst->arg2_const = arg2_const;
    inst->reg_arg_2 = id2;

    return inst;
}

instruction_t* append_cmp_cmd(basic_block_t* block, int id1, int id2, int arg1_const, int arg2_const) {
    if (block->len >= block->capacity) {
        block->capacity = block->capacity * DEFAULT_EXPANSION;
        block->instructions = realloc(block->instructions, sizeof(instruction_t) * block->capacity);
    }
    instruction_t* inst = &block->instructions[block->len++];

    inst->cmd = COMMAND_CMP;
    inst->arg1_const = arg1_const;
    inst->reg_arg_1 = id1;
    inst->arg2_const = arg2_const;
    inst->reg_arg_2 = id2;

    return inst;
}

instruction_t* prepend_cmd(basic_block_t* block, enum command cmd, int id1, int id2, int arg1_const, int arg2_const) {
    if (block->len >= block->capacity) {
        block->capacity = block->capacity * DEFAULT_EXPANSION;
        block->instructions = realloc(block->instructions, sizeof(instruction_t) * block->capacity);
    }

    if (block->len > 0) {
        instruction_t tmp1 = block->instructions[0];
        instruction_t tmp2;
        for (int i = 0; i < block->len; i++) {
            tmp2 = block->instructions[i+1];
            block->instructions[i+1] = tmp1;
            tmp1 = tmp2;
        }
    }

    instruction_t* inst = &block->instructions[0];
    block->len++;

    if (cmd == COMMAND_BR || cmd == COMMAND_JMP) {
        inst->cmd = cmd;
        inst->block_id_1 = id1;
        inst->block_id_2 = id2;
        return inst;
    }

    inst->cmd = cmd;
    inst->reg_out = new_reg();
    inst->arg1_const = arg1_const;
    inst->reg_arg_1 = id1;
    inst->arg2_const = arg2_const;
    inst->reg_arg_2 = id2;

    return inst;
}

instruction_t* append_br_cmd(basic_block_t* block, int reg_id, int block_id_1, int block_id_2) {
    if (block->len >= block->capacity) {
        block->capacity = block->capacity * DEFAULT_EXPANSION;
        block->instructions = realloc(block->instructions, sizeof(instruction_t) * block->capacity);
    }
    instruction_t* inst = &block->instructions[block->len++];

    inst->cmd = COMMAND_BR;
    inst->reg_arg_1 = reg_id;
    inst->block_id_1 = block_id_1;
    inst->block_id_2 = block_id_2;

    return inst;
}

instruction_t* append_end_cmd(basic_block_t* block) {
    if (block->len >= block->capacity) {
        block->capacity = block->capacity * DEFAULT_EXPANSION;
        block->instructions = realloc(block->instructions, sizeof(instruction_t) * block->capacity);
    }
    instruction_t* inst = &block->instructions[block->len++];

    inst->cmd = COMMAND_END;
    return inst;
}

// Register tracking
struct ident2reg {
    char* ident;
    int reg;
};

struct ident2reg_scope {
    int len;
    int capacity;
    struct ident2reg* entries;
    struct ident2reg_scope* prev;
};

struct ident2reg_scope* scope;

void init_ident2reg_scope() {
    scope = malloc(sizeof(struct ident2reg_scope));
    scope->entries = malloc(sizeof(struct ident2reg) * DEFAULT_CAPACITY);
    scope->capacity = DEFAULT_CAPACITY;
    scope->len = 0;
};

void new_ident2reg_scope() {
    struct ident2reg_scope* new_scope = malloc(sizeof(struct ident2reg_scope));
    new_scope->entries = malloc(sizeof(struct ident2reg) * DEFAULT_CAPACITY);
    new_scope->prev = scope;
    new_scope->len = 0;
    new_scope->capacity = DEFAULT_CAPACITY;
    scope = new_scope;
}

void pop_ident2reg_scope() {
    struct ident2reg_scope* head = scope;
    scope = scope->prev;
    free(head->entries);
    free(head);
}

struct ident2reg* find_reg(char* ident) {
    for (struct ident2reg_scope* s = scope; s != NULL; s = s->prev) {
        for (int i = s->len - 1; i >= 0; i--) {
            struct ident2reg* candidate = &s->entries[i];
            if (strcmp(candidate->ident, ident) == 0) {
                return candidate;
            }
        }
    }
    return NULL;
}

struct ident2reg* find_reg_in_scope(char* ident) {
    for (int i = scope->len - 1; i >= 0; i--) {
        struct ident2reg* candidate = &scope->entries[i];
        if (strcmp(candidate->ident, ident) == 0) {
            return candidate;
        }
    }
    return NULL;
}

void add_ident(char* ident, int reg) {
    struct ident2reg* old_ident = find_reg_in_scope(ident);
    if (old_ident != NULL) {
        old_ident->reg = reg;
        return;
    }

    if (scope->len >= scope->capacity) {
        scope->capacity = scope->capacity * DEFAULT_EXPANSION;
        scope->entries = realloc(scope->entries, sizeof(struct ident2reg) * scope->capacity);
    }

    char* ident_copy = malloc(sizeof(char) * strlen(ident) + 1);
    strcpy(ident_copy, ident);

    struct ident2reg* i2r = &scope->entries[scope->len];
    i2r->ident = ident_copy;
    i2r->reg = reg;

    scope->len++;
}

struct continuation {
    instruction_t* expr_value;
    basic_block_t* control_flow_cont;
};

instruction_t dummy;

struct continuation emit_ir_helper(astnode_t *node, basic_block_t* current) {
    instruction_t* inst;
    switch (node->kind) {
        case LITERAL:
            inst = append_cmd(current, COMMAND_MOV, node->value.integer, 0, TRUE, FALSE);
            return (struct continuation){inst, current};
        case EXPRESSION:
            if (node->op == NEG) {
                inst = emit_ir_helper(node->children[0], current).expr_value;
                basic_block_t* true_branch = new_block();
                basic_block_t* false_branch = new_block();
                basic_block_t* cont = new_block();

                // TODO: need this hack everywhere that blocks are created
                if (current->id == 0) {
                    true_branch->id = 0;
                    false_branch->id = 0;
                    cont->id = 0;
                }

                append_br_cmd(current, inst->reg_out, true_branch->id, false_branch->id);
                instruction_t* false_inst = append_cmd(true_branch, COMMAND_MOV, 0, 0, TRUE, FALSE);
                instruction_t* true_inst = append_cmd(false_branch, COMMAND_MOV, 1, 0, TRUE, FALSE);
                append_cmd(true_branch, COMMAND_JMP, cont->id, 0, FALSE, FALSE);
                append_cmd(false_branch, COMMAND_JMP, cont->id, 0, FALSE, FALSE);
                inst = append_cmd(cont, COMMAND_PHI, false_inst->reg_out, true_inst->reg_out, FALSE, FALSE);
                inst->block_id_1 = true_branch->id;
                inst->block_id_2 = false_branch->id;
                return (struct continuation){inst, cont};
            } else {
                instruction_t* left = emit_ir_helper(node->children[0], current).expr_value;
                instruction_t* right = emit_ir_helper(node->children[1], current).expr_value;
                switch (node->op) {
                    case ADD:
                        inst = append_cmd(current, COMMAND_ADD, left->reg_out, right->reg_out, FALSE, FALSE);
                        return (struct continuation){inst, current};
                    case SUB:
                        inst = append_cmd(current, COMMAND_SUB, left->reg_out, right->reg_out, FALSE, FALSE);
                        return (struct continuation){inst, current};
                    case MUL:
                        inst = append_cmd(current, COMMAND_MUL, left->reg_out, right->reg_out, FALSE, FALSE);
                        return (struct continuation){inst, current};
                    // TODO: DIV and MOD should not be simple instructions
                    case DIV:
                        inst = append_cmd(current, COMMAND_DIV, left->reg_out, right->reg_out, FALSE, FALSE);
                        return (struct continuation){inst, current};
                    case MOD:
                        inst = append_cmd(current, COMMAND_MOD, left->reg_out, right->reg_out, FALSE, FALSE);
                        return (struct continuation){inst, current};
                    case GT:
                        inst = append_cmp_cmd(current, left->reg_out, right->reg_out, FALSE, FALSE);
                        inst = append_cmd(current, COMMAND_SETG, inst->reg_out, 0, FALSE, FALSE);
                        return (struct continuation){inst, current};
                    case GE:
                        inst = append_cmp_cmd(current, left->reg_out, right->reg_out, FALSE, FALSE);
                        inst = append_cmd(current, COMMAND_SETGE, 0, 0, FALSE, FALSE);
                        return (struct continuation){inst, current};
                    case LT:
                        inst = append_cmp_cmd(current, left->reg_out, right->reg_out, FALSE, FALSE);
                        inst = append_cmd(current, COMMAND_SETL, 0, 0, FALSE, FALSE);
                        return (struct continuation){inst, current};
                    case LE:
                        inst = append_cmp_cmd(current, left->reg_out, right->reg_out, FALSE, FALSE);
                        inst = append_cmd(current, COMMAND_SETLE, 0, 0, FALSE, FALSE);
                        return (struct continuation){inst, current};
                    case EQ:
                        inst = append_cmp_cmd(current, left->reg_out, right->reg_out, FALSE, FALSE);
                        inst = append_cmd(current, COMMAND_SETZ, left->reg_out, right->reg_out, FALSE, FALSE);
                        return (struct continuation){inst, current};
                    case NEQ:
                        inst = append_cmp_cmd(current, left->reg_out, right->reg_out, FALSE, FALSE);
                        inst = append_cmd(current, COMMAND_SETNE, left->reg_out, right->reg_out, FALSE, FALSE);
                        return (struct continuation){inst, current};
                }
            }
            break;
        case DECLARATION:
            // Same as ASSIGNMENT
        case ASSIGNMENT:
            // How do I know which registers to track?
            // Since all data is stored in registers, assignment is a no-op
            // We simply need to remember which register is current
            // for each variable
            inst = emit_ir_helper(node->children[1], current).expr_value;
            inst = append_cmd(current, COMMAND_MOV, inst->reg_out, 0, FALSE, FALSE);
            add_ident(node->children[0]->ref, inst->reg_out);
            break;
        case WHILE:
            {
            basic_block_t* cond_block = new_block();
            basic_block_t* body_block = new_block();
            basic_block_t* wnext = new_block();

            basic_block_t* dummy = new_block();
            dummy->id = 0;
            int old_reg_counter = reg_counter;

            new_ident2reg_scope();
            emit_ir_helper(node->children[0], dummy);
            emit_ir_helper(node->children[1], dummy);
            struct ident2reg* idents = malloc(sizeof(struct ident2reg) * scope->len);
            int num_idents = scope->len;
            for (int i = 0; i < scope->len; i++) {
                idents[i] = scope->entries[i];
            }
            pop_ident2reg_scope();
            reg_counter = old_reg_counter;

            // Add PHI for cond
            new_ident2reg_scope();
            int total_phis = 0;
            for (int i = 0; i < num_idents; i++) {
                struct ident2reg i2r = idents[i];
                struct ident2reg* old_ir2 = find_reg(i2r.ident);

                if (old_ir2 != NULL) {
                    total_phis++;
                }
            }
            for (int i = 0; i < num_idents; i++) {
                struct ident2reg i2r = idents[i];
                struct ident2reg* old_ir2 = find_reg(i2r.ident);

                if (old_ir2 != NULL) {
                    inst = append_cmd(cond_block, COMMAND_PHI, i2r.reg + total_phis, old_ir2->reg, FALSE, FALSE);
                    inst->block_id_1 = body_block->id;
                    inst->block_id_2 = current->id;
                    add_ident(i2r.ident, inst->reg_out);

                    // Total jank
                    old_ir2->reg = inst->reg_out;
                }
            }

            append_cmd(current, COMMAND_JMP, cond_block->id, 0, FALSE, FALSE);
            struct continuation cond_cont = emit_ir_helper(node->children[0], cond_block);
            struct continuation body_cont = emit_ir_helper(node->children[1], body_block);
            pop_ident2reg_scope();
            free(idents);

            append_br_cmd(cond_cont.control_flow_cont, cond_cont.expr_value->reg_out, body_block->id, wnext->id);
            append_cmd(body_cont.control_flow_cont, COMMAND_JMP, cond_block->id, 0, FALSE, TRUE);

            if (current->id == 0) {
                cond_block->id = 0;
                body_block->id = 0;
                wnext->id = 0;
            }

            current = wnext;
            break;
            }
        case IF:
            inst = emit_ir_helper(node->children[0], current).expr_value;
            basic_block_t* true_branch = new_block();
            basic_block_t* false_branch = new_block();
            basic_block_t* next = new_block();

            if (current->id == 0) {
                true_branch->id = 0;
                false_branch->id = 0;
                next->id = 0;
            }

            new_ident2reg_scope();
            struct continuation true_cont = emit_ir_helper(node->children[1], true_branch);
            struct ident2reg* idents_true = malloc(sizeof(struct ident2reg) * scope->len);
            int num_idents_true = scope->len;
            for (int i = 0; i < scope->len; i++) {
                idents_true[i] = scope->entries[i];
            }
            pop_ident2reg_scope();
            new_ident2reg_scope();
            struct continuation false_cont = emit_ir_helper(node->children[2], false_branch);
            struct ident2reg* idents_false = malloc(sizeof(struct ident2reg) * scope->len);
            int num_idents_false = scope->len;
            for (int i = 0; i < scope->len; i++) {
                idents_false[i] = scope->entries[i];
            }
            pop_ident2reg_scope();
            append_br_cmd(current, inst->reg_out, true_branch->id, false_branch->id);
            append_cmd(true_cont.control_flow_cont, COMMAND_JMP, next->id, 0, FALSE, TRUE);
            append_cmd(false_cont.control_flow_cont, COMMAND_JMP, next->id, 0, FALSE, TRUE);

            // Add PHI commands
            for (int i = num_idents_true - 1; i >= 0; i--) {
                struct ident2reg i2r = idents_true[i];
                int found = FALSE;
                for (int j = num_idents_false - 1; j >= 0; j--) {
                    if (strcmp(idents_false[j].ident, i2r.ident) == 0) {
                        inst = append_cmd(next, COMMAND_PHI, i2r.reg, idents_false[j].reg, FALSE, FALSE);
                        inst->block_id_1 = true_branch->id;
                        inst->block_id_2 = false_branch->id;
                        add_ident(i2r.ident, inst->reg_out);
                        found = TRUE;
                        break;
                    }
                }

                if (!found) {
                    struct ident2reg* oldi2r = find_reg(i2r.ident);
                    if (oldi2r == NULL) {
                        continue;
                    }
                    inst = append_cmd(next, COMMAND_PHI, i2r.reg, oldi2r->reg, FALSE, FALSE);
                    inst->block_id_1 = true_branch->id;
                    inst->block_id_2 = current->id;
                    add_ident(i2r.ident, inst->reg_out);
                }
            }
            for (int i = num_idents_false - 1; i >= 0; i--) {
                struct ident2reg i2r = idents_false[i];
                int found = FALSE;
                for (int j = num_idents_true - 1; j >= 0; j--) {
                    if (strcmp(idents_false[j].ident, i2r.ident) == 0) {
                        found = TRUE;
                        break;
                    }
                }

                if (!found) {
                    struct ident2reg* oldi2r = find_reg(i2r.ident);
                    if (oldi2r == NULL) {
                        continue;
                    }
                    inst = append_cmd(next, COMMAND_PHI, i2r.reg, oldi2r->reg, FALSE, FALSE);
                    inst->block_id_1 = false_branch->id;
                    inst->block_id_2 = current->id;
                    add_ident(i2r.ident, inst->reg_out);
                }
            }
            free(idents_true);
            free(idents_false);

            current = next;
            break;
        case FOR:
            {
            emit_ir_helper(node->children[0], current);

            basic_block_t* for_cond_block = new_block();
            basic_block_t* for_body_block = new_block();
            basic_block_t* fnext = new_block();

            if (current->id == 0) {
                for_cond_block->id = 0;
                for_body_block->id = 0;
                fnext->id = 0;
            }

            // Dry run to find new idents
            basic_block_t* dummy = new_block();
            dummy->id=0;
            int old_reg_counter = reg_counter;
            new_ident2reg_scope();
            emit_ir_helper(node->children[1], dummy);
            emit_ir_helper(node->children[3], dummy);
            emit_ir_helper(node->children[2], dummy);
            struct ident2reg* idents = malloc(sizeof(struct ident2reg) * scope->len);
            int num_idents = scope->len;
            for (int i = 0; i < scope->len; i++) {
                idents[i] = scope->entries[i];
            }
            pop_ident2reg_scope();
            reg_counter = old_reg_counter;

            // Add PHI for cond
            new_ident2reg_scope();
            int total_phis = 0;
            for (int i = 0; i < num_idents; i++) {
                struct ident2reg i2r = idents[i];
                struct ident2reg* old_ir2 = find_reg(i2r.ident);

                if (old_ir2 != NULL) {
                    total_phis++;
                }
            }
            for (int i = 0; i < num_idents; i++) {
                struct ident2reg i2r = idents[i];
                struct ident2reg* old_ir2 = find_reg(i2r.ident);

                if (old_ir2 != NULL) {
                    inst = append_cmd(for_cond_block, COMMAND_PHI, i2r.reg + total_phis, old_ir2->reg, FALSE, FALSE);
                    inst->block_id_1 = for_body_block->id;
                    inst->block_id_2 = current->id;
                    add_ident(i2r.ident, inst->reg_out);

                    // Total jank
                    old_ir2->reg = inst->reg_out;
                }
            }

            append_cmd(current, COMMAND_JMP, for_cond_block->id, 0, FALSE, FALSE);
            struct continuation cond_cont = emit_ir_helper(node->children[1], for_cond_block);
            emit_ir_helper(node->children[3], for_body_block);
            emit_ir_helper(node->children[2], for_body_block);
            append_br_cmd(for_cond_block, cond_cont.expr_value->reg_out, for_body_block->id, fnext->id);
            pop_ident2reg_scope();

            free(idents);

            append_cmd(for_body_block, COMMAND_JMP, for_cond_block->id, 0, FALSE, TRUE);

            current = fnext;
            break;
            }
        case VAR:
            {
            // let's just leak memory
            int varreg = find_reg(node->ref)->reg;
            instruction_t* varinst = malloc(sizeof(instruction_t));
            varinst->reg_out = varreg;
            return (struct continuation){varinst, current};
            }
    }

    if (node->next != NULL) {
        return emit_ir_helper(node->next, current);
    }

    return (struct continuation) {NULL, current};
}

void sort_reverse_post_helper(basic_block_t* c, basic_block_t** order, int* idx, int* visited) {
    for (int i = 0; i < registry->len; i++) {
        if (visited[i] == 0) {
            visited[i] = c->id;
            break;
        }
        if (visited[i] == c->id) {
            return;
        }
    }
    struct basic_blocks next = block_sucessors(c);
    for (int i = 0; i < next.len; i++) {
        sort_reverse_post_helper(next.blocks[i], order, idx, visited);
    }
    if (next.len > 0) {
        free(next.blocks);
    }

    order[(*idx)++] = c;
}

void sort_reverse_post() {
    if (registry->len < 1) {
        return;
    }
    basic_block_t** post_order = malloc(sizeof(basic_block_t*) * registry->len);
    basic_block_t** reverse_post_order = malloc(sizeof(basic_block_t*) * registry->len);
    int* visited = calloc(sizeof(int), registry->len);
    int idx = 0;
    sort_reverse_post_helper(registry->blocks[0], post_order, &idx, visited);

    for (int i = 0; i < registry->len; i++) {
        reverse_post_order[i] = post_order[registry->len - i - 1];
    }

    free(registry->blocks);
    registry->blocks = reverse_post_order;
    registry->capacity = registry->len;
    free(post_order);
}

void postprocess_blocks() {
    basic_block_t** new_blocks = malloc(sizeof(basic_block_t*) * registry->len);
    int idx = 0;
    for (int i = 0; i < registry->len; i++) {
        if (/* registry->blocks[i]->len != 0 && */ registry->blocks[i]->id > 0) {
            new_blocks[idx++] = registry->blocks[i];
        } else {
            int id = registry->blocks[i]->id;
            for (int j = 0; j < registry->len; j++) {
                for (int k = 0; k < registry->blocks[i]->len; k++) {
                    instruction_t* inst = &registry->blocks[i]->instructions[k];
                    if (inst->block_id_1 == id) {
                        inst->block_id_1 = inst->block_id_1 + 1;
                    }
                    if (inst->block_id_2 == id) {
                        inst->block_id_2 = inst->block_id_2 + 1;
                    }
                }
            }
            free(registry->blocks[i]->instructions);
            free(registry->blocks[i]);
        }
    }
    free(registry->blocks);
    registry->blocks = new_blocks;
    registry->capacity = registry->len;
    registry->len = idx;

    sort_reverse_post();
}

basic_block_t* block_by_id(int id) {
    for (int i = 0; i < registry->len; i++) {
        if (registry->blocks[i]->id == id) {
            return registry->blocks[i];
        }
    }
    return NULL;
}

struct basic_blocks block_sucessors(basic_block_t* block) {
    struct basic_blocks val;
    instruction_t final_inst = block->instructions[block->len - 1];
    if (final_inst.cmd == COMMAND_JMP) {
        val.len = 1;
        val.blocks = malloc(sizeof(basic_block_t*));
        val.blocks[0] = block_by_id(final_inst.block_id_1);
        return val;
    }
    if (final_inst.cmd == COMMAND_BR) {
        val.len = 2;
        val.blocks = malloc(sizeof(basic_block_t*) * 2);
        val.blocks[0] = block_by_id(final_inst.block_id_2);
        val.blocks[1] = block_by_id(final_inst.block_id_1);
        return val;
    }
    if (final_inst.cmd == COMMAND_END) {
        val.len = 0;
        return val;
    }
    printf("This should never happen\n");
    exit(1);
}

struct basic_blocks block_predecessors(basic_block_t* block) {
    struct basic_blocks val;
    val.len = 0;
    val.blocks = malloc(sizeof(basic_block_t*) * 2);

    struct basic_blocks candidates;
    for (int i = 0; i < registry->len; i++) {
        candidates = block_sucessors(registry->blocks[i]);
        for (int j = 0; j < candidates.len; j++) {
            if (candidates.blocks[j]->id == block->id) {
                val.blocks[val.len++] = registry->blocks[i];
            }
        }
        if (candidates.len > 0) {
            free(candidates.blocks);
        }
    }

    return val;
}

void move_from_phi(basic_block_t* block, int move_to, int move_from) {
    if (block == NULL) {
        printf("This should never happen 2\n");
        exit(1);
    }

    if (block->len >= block->capacity) {
        block->capacity = block->capacity * DEFAULT_EXPANSION;
        block->instructions = realloc(block->instructions, sizeof(instruction_t) * block->capacity);
    }

    // Move jmp, br or end to be last
    block->len++;
    block->instructions[block->len - 1] = block->instructions[block->len - 2];

    // Add mov instruction
    instruction_t mov = {
        COMMAND_MOV, move_to, move_from, 0, FALSE, FALSE, 0, 0
    };
    block->instructions[block->len - 2] = mov;
}

void drop_phis(basic_block_t* block, int count) {
    block->len = block->len - count;

    for (int i = 0; i < block->len; i++) {
        block->instructions[i] = block->instructions[i + count];
    }
}

void remove_phis() {
    for (int i = 0; i < registry->len; i++) {
        int more_phis = TRUE;
        int idx = 0;
        basic_block_t* block = registry->blocks[i];
        while (more_phis) {
            instruction_t inst = block->instructions[idx++];
            if (inst.cmd == COMMAND_PHI) {
                move_from_phi(block_by_id(inst.block_id_1), inst.reg_out, inst.reg_arg_1);
                move_from_phi(block_by_id(inst.block_id_2), inst.reg_out, inst.reg_arg_2);
            } else {
                more_phis = FALSE;
            }
        }

        drop_phis(block, idx - 1);
    }
}

basic_block_t* emit_ir(astnode_t *node) {
    basic_block_t* block = new_block();
    struct continuation c = emit_ir_helper(node, block);
    append_end_cmd(c.control_flow_cont);
    return block;
}

struct block_registry* get_registry() {
    return registry;
}
