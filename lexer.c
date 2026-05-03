#include "lexer.h"

#define MAX 50   // Maximum buffer size

// List of keywords
char keywords[][10] = {
    "int","float","if","else",
    "while","return","char","for"
};

// Function to check if a word is a keyword or not
int isKeyword(char word[])
{
    for(int i = 0; i < 8; i++)
    {
        if(strcmp(word, keywords[i]) == 0)
            return 1;   // return if Word is a keyword
    }
    return 0;   // if Not a keyword
}

// lexical analyzer function
void lexicalAnalyzer(FILE *fp)
{
    char ch, buffer[MAX];   // ch = current character, buffer = for identifiers
    int i = 0;

    int openParen = 0, closeParen = 0;   // Count for parentheses

    // to read character by character
    while((ch = fgetc(fp)) != EOF)
    {
        // Check for Identifier or Keyword
        if(isalpha(ch))
        {
            buffer[i++] = ch;

            // Read full word (letters + digits)
            while(isalnum(ch = fgetc(fp)))
            {
                buffer[i++] = ch;
            }

            buffer[i] = '\0';  // End of string
            i = 0;

            // Check if keyword or identifier
            if(isKeyword(buffer))
                printf("Keyword: %s\n", buffer);
            else
                printf("Identifier: %s\n", buffer);

            fseek(fp, -1, SEEK_CUR);  // Move one position back
        }

        // Check for Number (multi-digit)
        else if(isdigit(ch))
        {
            char num[MAX];
            int j = 0;

            num[j++] = ch;

            // Read full number
            while(isdigit(ch = fgetc(fp)))
            {
                num[j++] = ch;
            }

            num[j] = '\0';

            printf("Number: %s\n", num);

            // Skip spaces to check next meaningful character
            while(ch == ' ' || ch == '\n' || ch == '\t')
            {
                ch = fgetc(fp);
            }

            // Check for missing semicolon
            if(ch != ';' && ch != ')' && ch != '}')
            {
                printf("Error: Missing semicolon\n");
            }

            fseek(fp, -1, SEEK_CUR);  // Move back
        }

        // Check for Relational Operators
        else if(ch == '<' || ch == '>' || ch == '=' || ch == '!')
        {
            char next = fgetc(fp);

            if(next == '=')
            {
                //if <=, >=, ==, !=
                printf("Relational Operator: %c%c\n", ch, next);
            }
            else
            {
                printf("Operator: %c\n", ch);
                fseek(fp, -1, SEEK_CUR);
            }
        }

        // Check for Arithmetic Operators
        else if(ch == '+' || ch == '-' || ch == '*' || ch == '/')
        {
            printf("Arithmetic Operator: %c\n", ch);
        }

        // Check for Special Symbols
        else if(ch == '(')
        {
            openParen++;   // Count opening parenthesis
            printf("Special Symbol: (\n");
        }
        else if(ch == ')')
        {
            closeParen++;  // Count closing parenthesis
            printf("Special Symbol: )\n");
        }
        else if(ch == '{' || ch == '}' || ch == ';' || ch == ',')
        {
            printf("Special Symbol: %c\n", ch);
        }

        // Ignore whitespace characters
        else if(isspace(ch))
        {
            continue;
        }

        // Handle invalid characters
        else
        {
            printf("Error: Invalid character '%c'\n", ch);
        }
    }

    // Check for unmatched parentheses
    if(openParen != closeParen)
    {
        printf("Error: Unmatched parentheses\n");
    }
}