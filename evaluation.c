#include "header.h"

//  evaluate_arguments() function evaluates the input command line arguments
//  USAGE: ./a.out input.c output.txt
status evaluate_arguments(int argc,char *argv[])
{ 
    if(argc!=3)
        goto error;

    if(argv[1][0] == '.')
        goto error;

    if(!strstr(argv[1],".c"))
        goto error;

    if( *(strstr(argv[1],".c")+2) != '\0' )
        goto error;
        
    int i=0,count=0;
    while( argv[1][i] )
    {
        if(argv[1][i++] == '.') count++;
        if (count==2) goto error;
    }

    if(argv[2][0] == '.')
        goto error;

    if(!strstr(argv[2],".html"))
        goto error;

    if( *(strstr(argv[2],".html")+5) != '\0' )
        goto error;
        
    i=0,count=0;
    while( argv[2][i] )
    {
        if(argv[2][i++] == '.') count++;
        if (count==2) goto error;
    }
    
    return SUCCESS;

    error:
    printf("Invalid CLA Input\nUSAGE: ./a.out input_file.c output_file.html\n\n");
    return FAILURE;
}

// open_file() will set streams for Input and Output file
status open_file(char *argv[],Parser *parser)
{
    //Input File
    parser->src = fopen(argv[1],"r+");
    if(!(parser->src))
    {
        perror("Memory Allocation Failed for input_file\n");
        return FAILURE;
    }


    //Output File
    parser->html = fopen(argv[2],"w+");
    if(!(parser->html))
    {
        perror("Memory Allocation Failed for output file\n");
        return FAILURE;
    }

    return SUCCESS;
}