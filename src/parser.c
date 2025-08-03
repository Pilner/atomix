#include "parser.h"
#include "ast.h"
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
	// Token 

}

ASTNode* declarations(Lexer* lexer) {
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

	switch (peekCurrentToken(lexer)->type) {
		case TK_LPAREN:
			return func_declarations(lexer, typeToken, idToken);
			break;
		case TK_ASSIGN:
		case TK_SEMICOLON:
			return var_declarations(lexer, typeToken, idToken);
			break;
		default:
			printf("Unknown token %s\n", peekCurrentToken(lexer)->lexeme);
			exit(1);
	}

}

ASTNode* var_declarations (Lexer* lexer, Token* typeToken, Token* idToken) {

	ASTNode* valueNode = NULL;

	if (peekCurrentToken(lexer)->type != TK_SEMICOLON) {
		Token* assignToken = getNextToken(lexer);
		if (!match(assignToken->type, TK_ASSIGN)) {
			printf("Expected =, got %s\n", assignToken->lexeme);
			return NULL;
		}

		valueNode = parse_literal(lexer);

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
	}


	ASTNode* node = malloc(sizeof(ASTNode));
	node->type = AST_DECLARATION;
	node->declaration.varType = typeToken->type;
	node->declaration.name = idToken->lexeme;
	node->declaration.value = valueNode;

	return node;
}

ASTNode* func_declarations(Lexer* lexer, Token* typeToken, Token* idToken) {
	ASTNode* node = malloc(sizeof(ASTNode));
	node->type = AST_FUNCTION;
	node->function.name = idToken->lexeme;
	node->function.tokenType = typeToken->type;

	int capacity = 2;  // initial capacity for parameter list
	int parameterLength = 0;
	ASTNode** parameters = malloc(sizeof(ASTNode*) * capacity);

	while (peekCurrentToken(lexer)->type != TK_RPAREN) {
		ASTNode* parameter = declarations(lexer);

		if (parameterLength >= capacity) {
			capacity *= 2;
			parameters = realloc(parameters, sizeof(ASTNode*) * capacity);
			if (!parameters) {
				fprintf(stderr, "Memory allocation failed\n");
				free(parameters);
				free(node);
				exit(1);
			}
		}

		parameters[parameterLength++] = parameter;

		// If parameters are comma-separated, consume the comma
		if (peekCurrentToken(lexer)->type == TK_COMMA) {
			getNextToken(lexer); // consume comma
		}

		// If parameter has any semi-colon, throw an error
		if (peekCurrentToken(lexer)->type == TK_SEMICOLON) {
			printf("Unexpected semi-colon (;) in function parameter\n");
			free(parameters);
			free(node);
			exit(1);
		}
	}

	getNextToken(lexer); // consume TK_RPAREN

	if (!match(peekCurrentToken(lexer)->type, TK_LCURLY)) {
		printf("Expected `{`\n");
		free(parameters);
		free(node);
		exit(1);
	}

	getNextToken(lexer); // consume TK_LCURLY

	ASTNode* definition = stmt(lexer);

	if (!match(peekCurrentToken(lexer)->type, TK_LCURLY)) {
		printf("Expected `}`\n");
		free(definition);
		free(parameters);
		free(node);
		exit(1);
	}

	getNextToken(lexer); // consume TK_RCURLY

	// Assign to node
	node->function.parameters = parameters;
	node->function.paramCount = parameterLength;
	node->function.definition = definition;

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
				addASTNode(&list, declarations(lexer));
				break;
			default:
				printf("Unknown error has occured\n");
				exit(1);
		}

		currToken = peekCurrentToken(lexer);
	}

	return list;
}





ASTList root (Lexer* lexer) {
	ASTList list = {0};
	Token* currToken = peekCurrentToken(lexer);
	while (currToken->type != TK_EOF) {

		stmt(lexer);

		Token* semicolonToken = getNextToken(lexer);

		if (!match(semicolonToken->type, TK_SEMICOLON)) {
			printf("Expected ';'\n");
			exit(1);
		}

		currToken = peekCurrentToken(lexer);
	}

	return list;
}


ASTNode* stmt (Lexer* lexer) {
	Token* currToken = peekCurrentToken(lexer);
	switch (currToken->type) {
		case TK_INT:
		case TK_FLOAT:
		case TK_DOUBLE:
		case TK_CHAR:
		case TK_STRING:
		case TK_BOOL:
			return declarations(lexer);
			break;
		default:
			printf("Unknown error has occured\n");
			exit(1);
	}
}
