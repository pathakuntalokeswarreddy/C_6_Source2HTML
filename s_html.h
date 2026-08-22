#ifndef S_HTML_H
#define S_HTML_H

ParserState state_idle(int ch,Parser *p);

ParserState state_preprocessor(int ch,Parser *p);
ParserState state_header(int ch,Parser *p);

ParserState state_single_line_comment(int ch,Parser *p);
ParserState state_multi_line_comment(int ch,Parser *p);

ParserState state_word(int ch,Parser *p);

ParserState state_number(int ch,Parser *p);
void numeric_literal(int ch,Parser *p);

ParserState state_character(int ch,Parser *p);

ParserState state_string(int ch,Parser *p);

#endif