
#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include "lexer.h"
#include "parser.h"
#include "semantic.h"
#include "rollback.h"

Token get_next_token(FILE *input_file);
ASTNode* parse(Token *tokens);
SymbolTable* analyze(ASTNode *ast);
int main(int argc, char *argv[]);

#endif //MAIN_H
