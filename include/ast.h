#ifndef ATOMIX_AST_H
#define ATOMIX_AST_H

#include "tokens.h"

typedef enum {
	AST_CHARLIT,
	AST_STRINGLIT,
	AST_INTLIT,
	AST_FLTLIT,
	AST_DOUBLELIT,
	AST_TRUE,
	AST_FALSE,

	AST_EXPRESSION,
	AST_DECLARATION,
	AST_FUNCTION,

} ASTType;

typedef struct ASTNode {
	ASTType type;
	union {
		struct {
			TokenType tokenType;
			char* value;
		} literal;

		struct {
			TokenType varType;
			char* name;
			struct ASTNode* value;
		} declaration;

		struct {
			TokenType op;
			struct ASTNode* left;
			struct ASTNode* right;
		} binary;

		struct {
			TokenType tokenType;
			char* name;
			int paramCount;
			struct ASTNode** parameters;
			struct ASTNode* definition;
		} function;
	};
} ASTNode;

typedef struct {
	ASTNode** nodes;
	int size, capacity;
} ASTList;

void printAST(ASTNode *node, int depth);
void printASTList(ASTList *list);
void addASTNode(ASTList* list, ASTNode* node);

#endif
