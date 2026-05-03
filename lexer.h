#ifndef LEXER_H      // to Prevent multiple inclusion of this header file
#define LEXER_H

#include <stdio.h>   // For FILE operations
#include <string.h>  // For string handling functions
#include <ctype.h>   // For character checking functions

void lexicalAnalyzer(FILE *fp);   // Function declaration for lexical analyzer

#endif  // End of header