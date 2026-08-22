#ifndef KEYWORDS_H
#define KEYWORDS_H

typedef enum { KEYWORD_NONE, KEYWORD_DATA, KEYWORD_CONTROL } KeywordType;

KeywordType get_keyword_type(const char* word);

#endif