#ifndef HEADER_H
#define HEADER_H

#include<stdio.h>
#include<string.h>
#include<ctype.h>

#define MAX_WORD_LEN 128
typedef enum {
    STATE_IDLE,
    STATE_WORD,
    STATE_NUMBER,
    STATE_STRING,
    STATE_CHARACTER,
    STATE_SINGLE_COMMENT,
    STATE_MULTI_COMMENT,
    STATE_PREPROCESSOR,
    STATE_HEADER
} ParserState;

typedef struct {
    FILE* src;
    FILE* html;
    ParserState state;

    char word[MAX_WORD_LEN];
    int index;
    int prev;

    int has_dot;
    int is_hex;

    int header_delimiter;

    int current_line;
} Parser;

typedef enum 
{
    FAILURE,
    SUCCESS
}status;

status evaluate_arguments(int argc,char *argv[]);

status open_file(char *argv[],Parser *parser);

status s_html(Parser *parser);

#endif