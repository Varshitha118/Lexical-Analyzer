#include "lexer.h"   //  header file for lexical analyzer function

int main()
{
    FILE *fp = fopen("input.txt", "r");   // Open input file in read mode

    if(fp == NULL)   // Check if file opened successfully or not
    {
        printf("File not found\n");   // Error message if file not found
        return 0; 
    }

    lexicalAnalyzer(fp);   // function Call

    fclose(fp);   // Close the file

    return 0;
}