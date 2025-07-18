#include "ast.h"
#include <stdio.h>
#include <stdlib.h>

void printAST(ASTNode *node, int depth) {
    for (int i = 0; i < depth; i++) printf("  ");

    switch (node->type) {
        case AST_DECLARATION:
            printf("Declaration %s (type %s):\n", node->declaration.name, tk_map[node->declaration.varType]);
            printAST(node->declaration.value, depth + 1);
            break;
        case AST_INTLIT: case AST_FLTLIT: case AST_DOUBLELIT:
        case AST_CHARLIT: case AST_STRINGLIT:
            printf("Literal: %s\n", node->literal.value);
            break;
        case AST_EXPRESSION:
            printf("Binary Op: %d\n", node->binary.op);
            printAST(node->binary.left, depth + 1);
            printAST(node->binary.right, depth + 1);
            break;
        default:
            printf("Unknown AST node\n");
    }
}


void printASTList(ASTList *list) {
    for (int i = 0; i < list->size; i++) {
        printAST(list->nodes[i], 0);
    }
}

void addASTNode(ASTList* list, ASTNode* node) {
	if (list->size == list->capacity) {
		list->capacity = list->capacity ? list->capacity * 2 : 4;
		list->nodes = realloc(list->nodes, list->capacity * sizeof(ASTNode *));
	}
	list->nodes[list->size++] = node;
}
