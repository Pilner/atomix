#include "parser.h"
#include "lexer.h"
#include "tokens.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

int match(TokenType x, TokenType y) {
	return x == y ? 1 : 0;
}

ASTNode* parse_literal(Lexer* lexer) {
	Token* currToken = getNextToken(lexer);
	ASTNode* node = malloc(sizeof(ASTNode));

	switch (currToken->type) {
		case TK_INTLIT:
			node->type = AST_INTLIT;
			node->literal.tokenType = currToken->type;
			break;
		case TK_FLTLIT:
			node->type = AST_FLTLIT;
			node->literal.tokenType = currToken->type;
			break;
		case TK_DOUBLELIT:
			node->type = AST_DOUBLELIT;
			node->literal.tokenType = currToken->type;
			break;
		case TK_CHARLIT:
			node->type = AST_CHARLIT;
			node->literal.tokenType = currToken->type;
			break;
		case TK_STRINGLIT:
			node->type = AST_STRINGLIT;
			node->literal.tokenType = currToken->type;
			break;
		case TK_TRUE:
			node->type = AST_TRUE;
			node->literal.tokenType = currToken->type;
			break;
		case TK_FALSE:
			node->type = AST_FALSE;
			node->literal.tokenType = currToken->type;
			break;
		default:
			printf("Expected literal, got %s\n", currToken->lexeme);
			free(node);
			return NULL;
	}

	node->literal.value = strdup(currToken->lexeme);
	return node;
}

ASTNode* parse_expression(Lexer* lexer) {
}

ASTNode* parse_declaration(Lexer* lexer) {
	Token* typeToken = getNextToken(lexer);
	if (!(
				match(typeToken->type, TK_INT) ||
				match(typeToken->type, TK_FLOAT) ||
				match(typeToken->type, TK_DOUBLE) ||
				match(typeToken->type, TK_CHAR) ||
				match(typeToken->type, TK_STRING) ||
				match(typeToken->type, TK_BOOL)

		 )) {
		printf("Expected type, got %s\n", typeToken->lexeme);
		return NULL;
	}

	Token* idToken = getNextToken(lexer);
	if (!match(idToken->type, TK_IDENTIFIER)) {
		printf("Expected identifier, got %s\n", typeToken->lexeme);
		return NULL;
	}

	Token* assignToken = getNextToken(lexer);
	if (!match(assignToken->type, TK_ASSIGN)) {
		printf("Expected =, got %s\n", assignToken->lexeme);
		return NULL;
	}

	ASTNode* valueNode = parse_literal(lexer);

	switch (typeToken->type) {
		case TK_INT:
			if (!match(valueNode->literal.tokenType, TK_INTLIT)) {
				printf("Expected integer literal, got %s\n", valueNode->literal.value);
				return NULL;
			}
			break;
		case TK_FLOAT:
			if (!match(valueNode->literal.tokenType, TK_FLTLIT)) {
				printf("Expected float literal, got %s\n", valueNode->literal.value);
				return NULL;
			}
			break;
		case TK_DOUBLE:
			if (!match(valueNode->literal.tokenType, TK_DOUBLELIT)) {
				printf("Expected double literal, got %s\n", valueNode->literal.value);
				return NULL;
			}
			break;
		case TK_CHAR:
			if (!match(valueNode->literal.tokenType, TK_CHARLIT)) {
				printf("Expected character literal, got %s\n", valueNode->literal.value);
				return NULL;
			}
			break;
		case TK_STRING:
			if (!match(valueNode->literal.tokenType, TK_STRINGLIT)) {
				printf("Expected string literal, got %s\n", valueNode->literal.value);
				return NULL;
			}
			break;
		case TK_BOOL:
			if (!(match(valueNode->literal.tokenType, TK_TRUE) || match(valueNode->literal.tokenType, TK_FALSE))) {
				printf("Expected boolean literal, got %s\n", valueNode->literal.value);
				return NULL;
			}
			break;
		default:
			printf("Unknown token %s\n", valueNode->literal.value);
			return NULL;
	}

	Token* semicolonToken = getNextToken(lexer);

	if (!match(semicolonToken->type, TK_SEMICOLON)) {
		printf("Expected ';'\n");
        return NULL;	
	}

	ASTNode* node = malloc(sizeof(ASTNode));
	node->type = AST_DECLARATION;
	node->declaration.varType = typeToken->type;
	node->declaration.name = idToken->lexeme;
	node->declaration.value = valueNode;

	return node;
}

ASTList parse_program(Lexer* lexer) {
	ASTList list = {0};
	Token* currToken = peekCurrentToken(lexer);
	while (currToken->type != TK_EOF) {

		switch (currToken->type) {
			case TK_INT:
			case TK_FLOAT:
			case TK_DOUBLE:
			case TK_CHAR:
			case TK_STRING:
			case TK_BOOL:
				addASTNode(&list, parse_declaration(lexer));
				break;
			default:
				printf("Unknown error has occured\n");
				exit(1);
		}

		currToken = peekCurrentToken(lexer);
	}

	return list;
}
