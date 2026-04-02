
#ifndef LEXER_H
#define LEXER_H

// Define the token types
typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_CONSTANT,
    TOKEN_OPERATOR,
    TOKEN_SEPARATOR,
    TOKEN_EOF,
    TOKEN_UNKNOWN
} TokenType;

// Define the token structure
typedef struct {
    TokenType type;
    char *lexeme;
    int line;
} Token;

#endif //LEXER_H
