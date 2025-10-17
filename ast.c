#include "ast.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

void destroy(astnode_t* node) {
    switch (node->kind) {
        case LITERAL:
            free(node);
            break;
        case WHILE:
        case DECLARATION:
        case ASSIGNMENT:
            destroy(node->children[0]);
            destroy(node->children[1]);
            free(node->children);
            destroy(node->next);
            free(node);
            break;
        case VAR:
            free(node);
            break;
        case IF:
            destroy(node->children[0]);
            destroy(node->children[1]);
            destroy(node->children[2]);
            free(node->children);
            destroy(node->next);
            free(node);
            break;
        case FOR:
            destroy(node->children[0]);
            destroy(node->children[1]);
            destroy(node->children[2]);
            destroy(node->children[3]);
            free(node->children);
            destroy(node->next);
            free(node);
            break;
        case EXPRESSION:
            switch (node->op) {
                case ADD:
                case SUB:
                case MUL:
                case DIV:
                case MOD:
                case GT:
                case GE:
                case LT:
                case LE:
                case EQ:
                case NEQ:
                    destroy(node->children[0]);
                    destroy(node->children[1]);
                    free(node->children);
                    free(node);
                    break;
                case NEG:
                    destroy(*(node->children));
                    free(node->children);
                    free(node);
                    break;
            }
    }
}

void print_node_helper(astnode_t* node, int indent_level) {
    if (node == NULL) {
        return;
    }
    char* indent = malloc(sizeof(char) * indent_level + 1);
    for (int i = 0; i < indent_level; i++) {
        indent[i] = '\t';
    }
    indent[indent_level] = '\0';
    switch (node->kind) {
        case LITERAL:
            switch (node->litkind) {
                case BOOLEAN:
                case INTEGER:
                    printf("%s%d\n", indent, node->value.integer);
                    break;
                case STRING:
                    printf("%s%s\n", indent, node->value.string);
                    break;
            }
            break;
        case WHILE:
            printf("%sWHILE\n", indent);
            print_node_helper(node->children[0], indent_level + 1);
            print_node_helper(node->children[1], indent_level + 1);
            printf("\n");
            print_node_helper(node->next, indent_level);
            break;
        case DECLARATION:
            printf("%sDECLARATION\n", indent);
            print_node_helper(node->children[0], indent_level + 1);
            print_node_helper(node->children[1], indent_level + 1);
            printf("\n");
            print_node_helper(node->next, indent_level);
            break;
        case ASSIGNMENT:
            printf("%sASSIGN\n", indent);
            print_node_helper(node->children[0], indent_level + 1);
            print_node_helper(node->children[1], indent_level + 1);
            printf("\n");
            print_node_helper(node->next, indent_level);
            break;
        case VAR:
            printf("%sVAR: %s\n", indent, node->ref);
            break;
        case IF:
            printf("%sIF\n", indent);
            print_node_helper(node->children[0], indent_level + 1);
            print_node_helper(node->children[1], indent_level + 1);
            print_node_helper(node->children[2], indent_level + 1);
            print_node_helper(node->next, indent_level);
            break;
        case FOR:
            printf("%sFOR\n", indent);
            print_node_helper(node->children[0], indent_level + 1);
            print_node_helper(node->children[1], indent_level + 1);
            print_node_helper(node->children[2], indent_level + 1);
            print_node_helper(node->children[3], indent_level + 1);
            print_node_helper(node->next, indent_level);
            break;
        case EXPRESSION:
            printf("%sOP: ", indent);
            switch (node->op) {
                case ADD:
                    printf(" ADD\n");
                    print_node_helper(node->children[0], indent_level + 1);
                    print_node_helper(node->children[1], indent_level + 1);
                    break;
                case SUB:
                    printf(" SUB\n");
                    print_node_helper(node->children[0], indent_level + 1);
                    print_node_helper(node->children[1], indent_level + 1);
                    break;
                case MUL:
                    printf(" MUL\n");
                    print_node_helper(node->children[0], indent_level + 1);
                    print_node_helper(node->children[1], indent_level + 1);
                    break;
                case DIV:
                    printf(" DIV\n");
                    print_node_helper(node->children[0], indent_level + 1);
                    print_node_helper(node->children[1], indent_level + 1);
                    break;
                case MOD:
                    printf(" MOD\n");
                    print_node_helper(node->children[0], indent_level + 1);
                    print_node_helper(node->children[1], indent_level + 1);
                    break;
                case GT:
                    printf(" GT\n");
                    print_node_helper(node->children[0], indent_level + 1);
                    print_node_helper(node->children[1], indent_level + 1);
                    break;
                case GE:
                    printf(" GE\n");
                    print_node_helper(node->children[0], indent_level + 1);
                    print_node_helper(node->children[1], indent_level + 1);
                    break;
                case LT:
                    printf(" LT\n");
                    print_node_helper(node->children[0], indent_level + 1);
                    print_node_helper(node->children[1], indent_level + 1);
                    break;
                case LE:
                    printf(" LE\n");
                    print_node_helper(node->children[0], indent_level + 1);
                    print_node_helper(node->children[1], indent_level + 1);
                    break;
                case EQ:
                    printf(" EQ\n");
                    print_node_helper(node->children[0], indent_level + 1);
                    print_node_helper(node->children[1], indent_level + 1);
                    break;
                case NEQ:
                    printf(" NEQ\n");
                    print_node_helper(node->children[0], indent_level + 1);
                    print_node_helper(node->children[1], indent_level + 1);
                    break;
                case NEG:
                    printf("%sNEG\n", indent);
                    print_node_helper(*(node->children), indent_level + 1);
                    break;
            }
    }
}

void print_node(astnode_t* node) {
    print_node_helper(node, 0);
}

astnode_t* new_int(int literal) {
    astnode_t* node = calloc(1, sizeof(astnode_t));
    node->kind = LITERAL;
    node->litkind = INTEGER;
    node->value.integer = literal;
    return node;
}

astnode_t* new_boolean(int literal) {
    astnode_t* node = calloc(1, sizeof(astnode_t));
    node->kind = LITERAL;
    node->litkind = BOOLEAN;
    node->value.integer = literal;
    return node;
}

astnode_t* new_string(char* literal) {
    astnode_t* node = calloc(1, sizeof(astnode_t));
    char* lit_copy = malloc(sizeof(char) * strlen(literal) + 1);
    strcpy(lit_copy, literal);
    node->kind = LITERAL;
    node->litkind = STRING;
    node->value.string = lit_copy;
    return node;
}

astnode_t* new_ident(char* ident) {
    astnode_t* node = calloc(1, sizeof(astnode_t));
    char* ident_copy = malloc(sizeof(char) * strlen(ident) + 1);
    strcpy(ident_copy, ident);
    node->ref = ident_copy;
    node->kind = VAR;
    return node;
}

astnode_t* new_assignment(astnode_t* ident, astnode_t* expr, astnode_t* next) {
    astnode_t* node = calloc(1, sizeof(astnode_t));
    astnode_t** children = malloc(sizeof(astnode_t*) * 2);
    children[0] = ident;
    children[1] = expr;
    node->children = children;
    node->next = next;
    node->kind = ASSIGNMENT;
    return node;
}

astnode_t* new_declaration(type_t type, astnode_t* ident, astnode_t* expr, astnode_t* next) {
    astnode_t* node = new_assignment(ident, expr, next);
    node->kind = DECLARATION;
    node->litkind = type;
    return node;
}

astnode_t* new_bin_expr(enum oper op, astnode_t* left, astnode_t* right) {
    astnode_t* node = calloc(1, sizeof(astnode_t));
    astnode_t** children = malloc(sizeof(astnode_t*) * 2);
    children[0] = left;
    children[1] = right;
    node->children = children;
    node->kind = EXPRESSION;
    node->op = op;
    return node;
}

astnode_t* new_unary_expr(enum oper op, astnode_t* child) {
    astnode_t* node = calloc(1, sizeof(astnode_t));
    astnode_t** children = malloc(sizeof(astnode_t*));
    *children = child;
    node->children = children;
    node->kind = EXPRESSION;
    node->op = op;
    return node;
}

astnode_t* new_if(astnode_t* cond, astnode_t* left, astnode_t* right, astnode_t* next) {
    astnode_t* node = calloc(1, sizeof(astnode_t));
    astnode_t** children = malloc(sizeof(astnode_t*) * 3);
    children[0] = cond;
    children[1] = left;
    children[2] = right;
    node->children = children;
    node->next = next;
    node->kind = IF;
    return node;
}

astnode_t* new_for(astnode_t* init, astnode_t* cond, astnode_t* update, astnode_t* inner, astnode_t* next) {
    astnode_t* node = calloc(1, sizeof(astnode_t));
    astnode_t** children = malloc(sizeof(astnode_t*) * 4);
    children[0] = init;
    children[1] = cond;
    children[2] = update;
    children[3] = inner;
    node->children = children;
    node->next = next;
    node->kind = FOR;
    return node;
}

astnode_t* new_while(astnode_t* cond, astnode_t* inner, astnode_t* next) {
    astnode_t* node = calloc(1, sizeof(astnode_t));
    astnode_t** children = malloc(sizeof(astnode_t*) * 2);
    children[0] = cond;
    children[1] = inner;
    node->children = children;
    node->next = next;
    node->kind = WHILE;
    return node;
}
