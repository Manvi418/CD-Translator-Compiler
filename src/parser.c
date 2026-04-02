
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/parser.h"

// Function to create a new AST node
ASTNode* create_node(NodeType type, ASTNode *left, ASTNode *right, char *value) {
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = type;
    node->left = left;
    node->right = right;
    node->value = value;
    return node;
}

ASTNode* parse_declaration(Token **tokens) {
    if ((*tokens)->type == TOKEN_KEYWORD && (strcmp((*tokens)->lexeme, "int") == 0 || strcmp((*tokens)->lexeme, "char") == 0)) {
        ASTNode *declaration_node = create_node(NODE_DECLARATION, NULL, NULL, (*tokens)->lexeme);
        (*tokens)++; // Consume type keyword
        if ((*tokens)->type == TOKEN_IDENTIFIER) {
            declaration_node->left = create_node(NODE_IDENTIFIER, NULL, NULL, (*tokens)->lexeme);
            (*tokens)++; // Consume identifier
        }
        return declaration_node;
    }
    return NULL;
}

ASTNode* parse_assignment(Token **tokens) {
    if ((*tokens)->type == TOKEN_IDENTIFIER) {
        ASTNode *assignment_node = create_node(NODE_ASSIGNMENT, NULL, NULL, (*tokens)->lexeme);
        (*tokens)++; // Consume identifier
        if ((*tokens)->type == TOKEN_OPERATOR && strcmp((*tokens)->lexeme, "=") == 0) {
            (*tokens)++; // Consume '='
            if ((*tokens)->type == TOKEN_CONSTANT) {
                assignment_node->left = create_node(NODE_CONSTANT, NULL, NULL, (*tokens)->lexeme);
                (*tokens)++; // Consume constant
            } else if ((*tokens)->type == TOKEN_IDENTIFIER) {
                assignment_node->left = create_node(NODE_IDENTIFIER, NULL, NULL, (*tokens)->lexeme);
                (*tokens)++; // Consume identifier
            }
        }
        return assignment_node;
    }
    return NULL;
}

ASTNode* parse_statement(Token **tokens) {
    ASTNode *node = parse_declaration(tokens);
    if (node) return node;

    node = parse_assignment(tokens);
    if (node) return node;

    if ((*tokens)->type == TOKEN_KEYWORD && strcmp((*tokens)->lexeme, "return") == 0) {
        (*tokens)++; // Consume 'return'
        ASTNode *return_node = create_node(NODE_RETURN_STATEMENT, NULL, NULL, NULL);
        if ((*tokens)->type == TOKEN_CONSTANT) {
            return_node->left = create_node(NODE_CONSTANT, NULL, NULL, (*tokens)->lexeme);
            (*tokens)++; // Consume the constant
        }
        return return_node;
    }
    return NULL;
}

// Function to parse a program
ASTNode* parse_program(Token **tokens) {
    ASTNode *program_node = create_node(NODE_PROGRAM, NULL, NULL, NULL);
    ASTNode *current_statement = NULL;

    while ((*tokens)->type != TOKEN_EOF) {
        ASTNode *statement = parse_statement(tokens);
        if (statement) {
            if (current_statement == NULL) {
                program_node->left = statement;
                current_statement = statement;
            } else {
                current_statement->right = statement;
                current_statement = statement;
            }
        } else {
            (*tokens)++; // Only advance if no statement was matched
        }
    }

    return program_node;
}

// Main parse function
ASTNode* parse(Token *tokens) {
    return parse_program(&tokens);
}
