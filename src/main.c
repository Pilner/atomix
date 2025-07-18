#include <stdio.h>
#include "fileread.h"
#include "optflags.h"
#include "lexer.h"
#include "parser.h"

int main(int argc, char *argv[]) {

	/* printf("count: %d - command: %s", argc, argv[1]); */
	int flag = parseOptionFlags(argc, argv);

	if (flag == 1) {
		return 1;
	}

	if (inputFile) {
		if (readATXFile(inputFile)) {
			printf("Error Reading File\n");
			return 1;
		}
	}

	Lexer *lexer = initializeLexer(file_contents);
	ASTList list = parse_program(lexer);

	printASTList(&list);




	// while(peekCurrentToken(lexer)->type != TK_EOF) {

	// 	printf("%s\t\t%s\n", tk_map[peekCurrentToken(lexer)->type], peekCurrentToken(lexer)->lexeme);

	// 	getNextToken(lexer);
	// }


	return 0;
}
