
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/semantic.h"
#include "../include/parser.h"

SymbolTable* create_symbol_table() {
    SymbolTable *table = (SymbolTable*)malloc(sizeof(SymbolTable));
    table->head = NULL;
    table->error_count = 0;
    return table;
}

void add_symbol(SymbolTable *table, char *name, char *type, int line) {
    Symbol *symbol = (Symbol*)malloc(sizeof(Symbol));
    symbol->name = name;
    symbol->type = type;
    symbol->line = line;
    symbol->next = table->head;
    table->head = symbol;
}

Symbol* find_symbol(SymbolTable *table, char *name) {
    Symbol *current = table->head;
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void analyze_ast(ASTNode *node, SymbolTable *table) {
    if (node == NULL) {
        return;
    }

    if (node->type == NODE_DECLARATION) {
        // Declaration adds a new symbol, we don't need to check it
        add_symbol(table, node->left->value, node->value, 0);
        // We visit 'right' for next statements, but skip 'left' to avoid false error
        analyze_ast(node->right, table);
        return; 
    }

    if (node->type == NODE_IDENTIFIER || node->type == NODE_ASSIGNMENT) {
        // Check if identifier exists in symbol table
        char *id_name = node->value;
        if (id_name && find_symbol(table, id_name) == NULL) {
            printf("\n  [Semantic Error] Undeclared variable '%s' used!\n", id_name);
            table->error_count++;
        }
    }

    analyze_ast(node->left, table);
    analyze_ast(node->right, table);
}

SymbolTable* analyze(ASTNode *ast) {
    SymbolTable *table = create_symbol_table();
    analyze_ast(ast, table);
    return table;
}
