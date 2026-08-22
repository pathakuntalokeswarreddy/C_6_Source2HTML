#include "keyword.h"

#include <string.h>

static const char* data_keywords[] = {"char",  "short",  "int",    "long",
                                      "float", "double", "signed", "unsigned",
                                      "void",  NULL};

static const char* control_keywords[] = {
    "auto",   "break",    "case",   "const",    "continue", "default",
    "do",     "else",     "enum",   "extern",   "for",      "goto",
    "if",     "register", "return", "sizeof",   "static",   "struct",
    "switch", "typedef",  "union",  "volatile", "while",    NULL};

KeywordType get_keyword_type(const char* word) {
    int i;

    for (i = 0; data_keywords[i] != NULL; i++) {
        if (strcmp(word, data_keywords[i]) == 0)
            return KEYWORD_DATA;
    }

    for (i = 0; control_keywords[i] != NULL; i++) {
        if (strcmp(word, control_keywords[i]) == 0)
            return KEYWORD_CONTROL;
    }

    return KEYWORD_NONE;
}