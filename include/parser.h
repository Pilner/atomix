#ifndef ATOMIX_PARSER_H
#define ATOMIX_PARSER_H

#include "ast.h"
#include "lexer.h"

ASTNode* parse_literal(Lexer* lexer);
ASTNode* parse_expression(Lexer* lexer);
ASTNode* parse_declaration(Lexer* lexer);
ASTList parse_program(Lexer* lexer);

#endif
