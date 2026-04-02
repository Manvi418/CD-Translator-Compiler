
#ifndef ROLLBACK_H
#define ROLLBACK_H

#include "lexer.h"
#include "parser.h"
#include "semantic.h"

void checkpoint_tokens(Token *tokens);
Token* rollback_tokens();

void checkpoint_ast(ASTNode *ast);
ASTNode* rollback_ast();

void checkpoint_symbol_table(SymbolTable *table);
SymbolTable* rollback_symbol_table();

void trigger_rollback(int checkpoint_id);

#endif //ROLLBACK_H
