#ifndef HTML_H
#define FTML_H

status html_begin(FILE *fp);

status html_end(FILE *fp);

void char_to_html(int ch,Parser *p);

void html_line_number_begin(FILE* fp);
void html_line_number_end(FILE* fp);

void html_preprocessor_begin(FILE *fp);
void html_preprocessor_end(FILE* fp);

void html_header_begin(FILE *fp);
void html_header_end(FILE* fp);

void html_comment_begin(FILE *fp);
void html_comment_end(FILE *fp);

void html_data_keyword_begin(FILE *fp);
void html_data_keyword_end(FILE* fp);

void html_control_keyword_begin(FILE *fp);
void html_control_keyword_end(FILE* fp);

void html_number_begin(FILE *fp);
void html_number_end(FILE *fp);

void html_string_begin(FILE* fp);
void html_string_end(FILE* fp);

void html_character_begin(FILE* fp);
void html_character_end(FILE* fp); 

#endif
