#include "header.h"
#include "html.h"

status html_begin(FILE *fp)
{
    fprintf(fp,
            "<!DOCTYPE html>\n"
            "<html>\n"
            "<head>\n"
            "<title>Source2HTML</title>\n"

            "<style>\n"

            "body{\n"
            "background:black;\n"
            "color:white;\n"
            "font-family:monospace;\n"
            "font-size:16px;\n"
            "}\n"

            "pre{\n"
            "white-space:pre-wrap;\n"
            "}\n"

            "</style>\n"

            "</head>\n"

            "<body>\n"
            "<pre>\n");
}

status html_end(FILE *fp)
{
    fprintf(fp,"</pre>\n"
            "</body>\n"
            "</html>\n");
}

// Helper function to write a character to the HTML output, escaping special
// characters and handling line numbers.
void char_to_html(int ch,Parser *p)
{
    FILE *fp = p->html;

    if(ch=='<')
        fprintf(fp,"&lt");
    else if(ch=='>')
        fprintf(fp,"&gt");
    else if(ch=='\n')
    {
        (p->current_line)++;
   
        html_line_number_begin(p->html);
        fprintf(fp,"%d\t",p->current_line);
        html_line_number_end(p->html);
        
    }
    else
        fprintf(fp,"%c",ch);
    
}


void html_line_number_begin(FILE* fp) 
{
    fprintf(fp, "<span style=\"color:grey;\">");
}
void html_line_number_end(FILE* fp) 
{
    fprintf(fp, "</span>");
}


void html_preprocessor_begin(FILE* fp) 
{
    fprintf(fp, "<span style=\"color:purple;\">");
}
void html_preprocessor_end(FILE* fp) 
{
    fprintf(fp, "</span>");
}


void html_header_begin(FILE* fp) 
{
    fprintf(fp, "<span style=\"color:lightblue;\">");
}
void html_header_end(FILE* fp) 
{
    fprintf(fp, "</span>");
}


void html_comment_begin(FILE* fp) 
{
    fprintf(fp, "<span style=\"color:grey;\">");
}
void html_comment_end(FILE* fp) 
{
    fprintf(fp, "</span>");
}


void html_data_keyword_begin(FILE* fp) 
{
    fprintf(fp, "<span style=\"color:#E06C75;\">");
}
void html_data_keyword_end(FILE* fp) 
{
    fprintf(fp, "</span>");
}


void html_control_keyword_begin(FILE* fp) 
{
    fprintf(fp, "<span style=\"color:purple;\">");
}
void html_control_keyword_end(FILE* fp) 
{
    fprintf(fp, "</span>");
}


void html_number_begin(FILE* fp) 
{
    fprintf(fp, "<span style=\"color:lightgreen;\">");
}
void html_number_end(FILE* fp) 
{
    fprintf(fp, "</span>");
}


void html_string_begin(FILE* fp) 
{
    fprintf(fp, "<span style=\"color:lightblue;\">");
}
void html_string_end(FILE* fp) 
{
    fprintf(fp, "</span>");
}


void html_character_begin(FILE* fp) 
{
    fprintf(fp, "<span style=\"color:lightblue;\">");
}
void html_character_end(FILE* fp) 
{
    fprintf(fp, "</span>");
}
