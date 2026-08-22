#include "header.h"
#include "html.h"

int main(int argc, char *argv[])
{
    Parser parser;

    //evaluates input command line arguments
    //usage: ./a.out input.c output.html
    if(evaluate_arguments(argc,argv) == SUCCESS)
    {
        //sets input and output streams
        if( open_file(argv,&parser) )
        {
            //writes head part of html document
            html_begin(parser.html);

            //parces the input .c file and writes into .html file
            s_html(&parser);

            //closes all opened tags of html document
            html_end(parser.html);

            //closes input and output streams
            fclose(parser.src);
            fclose(parser.html);

            printf("HTML Generated Successfully\n");
        }
        else
            return FAILURE;
    }
    else
        return FAILURE;
}

//./source2html.out input_file.c output.html