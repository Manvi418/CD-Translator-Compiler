
#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"

// Define the AST node types
typedef enum {
    NODE_PROGRAM,
    NODE_DECLARATION,
    NODE_ASSIGNMENT,
    NODE_IF_STATEMENT,
    NODE_RETURN_STATEMENT,
    NODE_CONSTANT,
    NODE_IDENTIFIER
} NodeType;

// Define the AST node structure
typedef struct ASTNode {
    NodeType type;
    struct ASTNode *left;
    struct ASTNode *right;
    char *value;
} ASTNode;

#endif //PARSER_H
