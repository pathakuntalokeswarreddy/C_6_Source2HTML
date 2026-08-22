#include "header.h"
#include "s_html.h"
#include "html.h"
#include "keyword.h"

// State handling functions for specific parser states.


// State handling function for the preprocessor state
ParserState state_preprocessor(int ch,Parser *p)
{
    if(ch=='<')
    {
        html_preprocessor_end(p->html);
        html_header_begin(p->html);
        char_to_html(ch,p);
        p->header_delimiter = '>';
        return STATE_HEADER;
    }
    else if(ch=='\"')
    {
        html_preprocessor_end(p->html);
        html_header_begin(p->html);
        char_to_html(ch,p);
        p->header_delimiter = '"';
        return STATE_HEADER;
    }

    char_to_html(ch,p);
    return STATE_PREPROCESSOR;
}


// State handling function for the header state, which 
// processes characters within a header directive.
ParserState state_header(int ch,Parser *p)
{
    char_to_html(ch,p);

    if(ch==p->header_delimiter)
    {
        html_header_end(p->html);
        return STATE_IDLE;
    }
    else
        return STATE_HEADER;
}


// State handling function for the single-line comment state, which processes
// characters that are part of a single-line comment.
ParserState state_single_line_comment(int ch,Parser *p)
{
    if(ch=='\n')
    {
        html_comment_end(p->html);
        ungetc(ch,p->src);
        return STATE_IDLE;
    }
    else
    {
        char_to_html(ch,p);
        return STATE_SINGLE_COMMENT;
    }
}


// State handling function for the multi-line comment state, which processes
// characters that are part of a multi-line comment.
ParserState state_multi_line_comment(int ch,Parser *p)
{
    char_to_html(ch,p);

    if(p->prev=='*' && ch=='/')
    {
        html_comment_end(p->html);
        return STATE_IDLE;
    }
    else
    {
        p->prev = ch;
        return STATE_MULTI_COMMENT;
    }
}


// State handling function for the word state, which processes characters
// that are part of an identifier or keyword.
ParserState state_word(int ch,Parser *p)
{
    if(isalnum(ch) || ch=='_')
    {
        if(p->index < MAX_WORD_LEN)
        {
            p->word[(p->index)++]=ch;
            return STATE_WORD;
        }
    }
    p->word[(p->index)++]='\0';

    KeywordType type = get_keyword_type(p->word);
    switch(type)
    {
        case KEYWORD_DATA:
        {
            html_data_keyword_begin(p->html);
            fprintf(p->html,"%s",p->word);
            html_data_keyword_end(p->html);
            break;
        }
        case KEYWORD_CONTROL:
        {
            html_control_keyword_begin(p->html);
            fprintf(p->html,"%s",p->word);
            html_control_keyword_end(p->html);
            break;
        }
        default:
        {
            fprintf(p->html,"%s",p->word);
            break;
        }
    }

    ungetc(ch, p->src);
    return STATE_IDLE;

}


// Helper function for the number state, which processes characters
// that are part of a numeric literal.
void numeric_literal(int ch,Parser *p) 
{
    if (p->index < MAX_WORD_LEN - 1)
        p->word[p->index++] = ch;
}


// State handling function for the number state, which processes characters
// that are part of a numeric literal.
ParserState state_number(int ch,Parser *p) 
{
    // Decimal digits
    if (isdigit((unsigned char)ch)) {
        numeric_literal(ch,p);
        return STATE_NUMBER;
    }

    // Hex prefix
    if ((ch == 'x' || ch == 'X') && p->index == 1 && p->word[0] == '0') {
        p->is_hex = 1;
        numeric_literal(ch,p);
        return STATE_NUMBER;
    }

    // Hex digits
    if (p->is_hex && isxdigit((unsigned char)ch)) {
        numeric_literal(ch,p);
        return STATE_NUMBER;
    }

    // Floating point
    if (ch == '.' && !p->is_hex && !p->has_dot) {
        p->has_dot = 1;
        numeric_literal(ch,p);
        return STATE_NUMBER;
    }

    p->word[p->index] = '\0';

    html_number_begin(p->html);
    fprintf(p->html, "%s", p->word);
    html_number_end(p->html);

    ungetc(ch, p->src);

    return STATE_IDLE;
}


// State handling function for the character state, which processes characters
// that are part of a character literal.
ParserState state_character(int ch,Parser *p)
{
    char_to_html(ch,p);

    if(ch=='\'')
    {
        html_character_end(p->html);
        return STATE_IDLE;
    }
    else
        return STATE_CHARACTER;
}


// State handling function for the string state, which processes characters
// that are part of a string literal.
ParserState state_string(int ch,Parser *p)
{
    char_to_html(ch,p);

    if(ch=='\"')
    {
        html_string_end(p->html);
        return STATE_IDLE;
    }
    else
        return STATE_STRING;
}