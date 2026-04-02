
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/lexer.h"

// Function to check if a string is a keyword
int is_keyword(char *str) {
    char *keywords[] = {"int", "char", "if", "else", "while", "return"};
    for (int i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
        if (strcmp(str, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to get the next token from the input
Token get_next_token(FILE *input_file) {
    int c;
    int line = 1;
    char lexeme[256];
    int i = 0;

    while ((c = fgetc(input_file)) != EOF) {
        if (c == '\n') {
            line++;
        }

        if (isspace(c)) {
            continue;
        }

        if (isalpha(c)) {
            lexeme[i++] = c;
            while (isalnum(c = fgetc(input_file))) {
                lexeme[i++] = c;
            }
            ungetc(c, input_file);
            lexeme[i] = '\0';
            if (is_keyword(lexeme)) {
                return (Token){TOKEN_KEYWORD, strdup(lexeme), line};
            } else {
                return (Token){TOKEN_IDENTIFIER, strdup(lexeme), line};
            }
        }

        if (isdigit(c)) {
            lexeme[i++] = c;
            while (isdigit(c = fgetc(input_file))) {
                lexeme[i++] = c;
            }
            ungetc(c, input_file);
            lexeme[i] = '\0';
            return (Token){TOKEN_CONSTANT, strdup(lexeme), line};
        }

        if (ispunct(c)) {
            lexeme[i++] = c;
            lexeme[i] = '\0';
            return (Token){TOKEN_OPERATOR, strdup(lexeme), line};
        }
    }

    return (Token){TOKEN_EOF, "", line};
}
