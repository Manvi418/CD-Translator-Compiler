
#ifndef SEMANTIC_H
#define SEMANTIC_H

// Define the symbol table entry structure
typedef struct Symbol {
    char *name;
    char *type;
    int line;
    struct Symbol *next;
} Symbol;

// Define the symbol table structure
typedef struct {
    Symbol *head;
    int error_count;
} SymbolTable;

#endif //SEMANTIC_H
