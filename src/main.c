
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/main.h"
#include "../include/parser.h"
#include "../include/semantic.h"
#include "../include/rollback.h"

// Helper to print AST to terminal
void print_ast(ASTNode *node, int indent) {
    if (node == NULL) return;
    for (int i = 0; i < indent; i++) printf("  ");
    printf("Type: %d", node->type);
    if (node->value) printf(", Value: %s", node->value);
    printf("\n");
    print_ast(node->left, indent + 1);
    print_ast(node->right, indent + 1);
}

// Helper to print AST to file
void fprint_ast(FILE *file, ASTNode *node, int indent) {
    if (node == NULL) return;
    for (int i = 0; i < indent; i++) fprintf(file, "  ");
    fprintf(file, "Type: %d", node->type);
    if (node->value) fprintf(file, ", Value: %s", node->value);
    fprintf(file, "\n");
    fprint_ast(file, node->left, indent + 1);
    fprint_ast(file, node->right, indent + 1);
}

int main(int argc, char *argv[]) {
    char input_filename[256];
    
    if (argc > 1) {
        strcpy(input_filename, argv[1]);
    } else {
        strcpy(input_filename, "input.c");
    }

    char backup_filename[] = "output/backup_output.txt";

    FILE *input_file = fopen(input_filename, "r");
    if (!input_file) {
        printf("Error: Could not open input file '%s' for reading.\n", input_filename);
        return 1;
    }

    FILE *backup_file = fopen(backup_filename, "w");
    if (!backup_file) {
        printf("Warning: Could not create backup output file.\n");
    }

    // Phase 1: Lexical Analysis
    printf("\n[Phase 1] Lexical Analysis...\n");
    Token tokens[100];
    int token_count = 0;
    while ((tokens[token_count] = get_next_token(input_file)).type != TOKEN_EOF) {
        printf("  Token: %d, Lexeme: %s, Line: %d\n", tokens[token_count].type, tokens[token_count].lexeme, tokens[token_count].line);
        if (backup_file) fprintf(backup_file, "Token: %d, Lexeme: %s, Line: %d\n", tokens[token_count].type, tokens[token_count].lexeme, tokens[token_count].line);
        token_count++;
    }
    checkpoint_tokens(tokens);

    // Phase 2: Syntax Analysis
    printf("\n[Phase 2] Syntax Analysis...\n");
    ASTNode *ast = parse(tokens);
    if (ast) {
        print_ast(ast, 1);
        if (backup_file) {
            fprintf(backup_file, "\n--- AST ---\n");
            fprint_ast(backup_file, ast, 1);
        }
        checkpoint_ast(ast);
    }

    // Phase 3: Semantic Analysis
    printf("\n[Phase 3] Semantic Analysis...\n");
    SymbolTable *symbol_table = analyze(ast);
    if (symbol_table) {
        if (symbol_table->error_count > 0) {
            trigger_rollback(2); // Rollback to Checkpoint 2 (AST)
        } else {
            Symbol *current = symbol_table->head;
            while (current != NULL) {
                printf("  Symbol: %s, Type: %s\n", current->name, current->type);
                if (backup_file) fprintf(backup_file, "Symbol: %s, Type: %s\n", current->name, current->type);
                current = current->next;
            }
            checkpoint_symbol_table(symbol_table);
        }
    }

    printf("\n--- DONE ---\n");

    fclose(input_file);
    if (backup_file) fclose(backup_file);
    return 0;
}
