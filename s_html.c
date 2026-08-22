#include "header.h"
#include "s_html.h"
#include "html.h"


// Main parsing function that reads the source file character by character
// and transitions between states based on the current character and state.
status s_html(Parser *parser)
{
    //initialising state and line number
    parser->state = STATE_IDLE;
    parser->current_line = 1;
    int ch;
    
    //printing first line number
    html_line_number_begin(parser->html);
    fprintf(parser->html,"%d\t",parser->current_line);
    html_line_number_end(parser->html);


    // Handles state transitions and calls the corresponding functions.
    while( (ch=fgetc(parser->src)) != EOF )
    {
        switch(parser->state)
        {
            case STATE_IDLE:
            {
                parser->state = state_idle(ch,parser);
                break;
            }
            case STATE_WORD:
            {
                parser->state = state_word(ch,parser);
                break;
            }
            case STATE_NUMBER:
            {
                parser->state = state_number(ch,parser);
                break;
            }
            case STATE_STRING:
            {
                parser->state = state_string(ch,parser);
                break;
            }
            case STATE_CHARACTER:
            {
                parser->state = state_character(ch,parser);
                break;
            }
            case STATE_SINGLE_COMMENT:
            {
                parser->state = state_single_line_comment(ch,parser);
                break;   
            }
            case STATE_MULTI_COMMENT:
            {
                parser->state = state_multi_line_comment(ch,parser);
                break;   
            }
            case STATE_PREPROCESSOR:
            {
                parser->state = state_preprocessor(ch,parser);
                break;
            }
            case STATE_HEADER:
            {
                parser->state = state_header(ch,parser);
                break;
            }
        }
    }
}

// State handling functions for different parser states.
// Each function processes the current character and determines the next state.
ParserState state_idle(int ch,Parser *p)
{

    if(ch=='#')
    {
        html_preprocessor_begin(p->html);
        char_to_html(ch,p);
        return STATE_PREPROCESSOR;
    }

    else if(ch=='\"')
    { 
        html_string_begin(p->html);
        char_to_html(ch,p);
        return STATE_STRING;
    }

    else if(ch=='/')
    {
        p->prev = ch;
        ch=fgetc(p->src);
        if(ch == '/')
        {
            html_comment_begin(p->html);
            char_to_html(p->prev,p);
            char_to_html(ch,p);
            return STATE_SINGLE_COMMENT;
        }
        else if(ch =='*')
        {
            html_comment_begin(p->html);
            char_to_html(p->prev,p);
            char_to_html(ch,p);
            return STATE_MULTI_COMMENT;
        }
        
        ungetc(ch,p->src);
        char_to_html(p->prev,p);
        return STATE_IDLE;   
    }

    else if(isalpha(ch) || ch=='_')
    {
        p->index=0;
        p->word[(p->index)++]=ch;
        return STATE_WORD;
    }

    else if(isdigit(ch))
    {
        p->index = 0;
        p->has_dot = 0;
        p->is_hex = 0;
        p->word[p->index++] = ch;
        return STATE_NUMBER;
    }

    else if(ch=='\'')
    {
        html_character_begin(p->html);
        char_to_html(ch,p);
        return STATE_CHARACTER;
    }
    
    char_to_html(ch,p);
    return STATE_IDLE;
}