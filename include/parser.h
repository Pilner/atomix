#ifndef ATOMIX_PARSER_H
#define ATOMIX_PARSER_H

#include "ast.h"
#include "lexer.h"

ASTNode* parse_literal(Lexer* lexer);
ASTNode* parse_expression(Lexer* lexer);
ASTList parse_program(Lexer* lexer);


ASTList root (Lexer* lexer);
ASTNode* stmt (Lexer* lexer);
ASTNode* declarations(Lexer* lexer);
ASTNode* var_declarations (Lexer* lexer, Token* typeToken, Token* idToken);
ASTNode* func_declarations (Lexer* lexer, Token* typeToken, Token* idToken);


#endif
