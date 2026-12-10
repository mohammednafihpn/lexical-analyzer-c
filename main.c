#include <stdio.h>
#include <string.h>
#include "lexer.h"
const char* getTypeName(TokenType type)
{
    switch(type)
    {
        case KEYWORD:
            return "Keyword";
        case IDENTIFIER:
            return "Identifier";
        case CONSTANT:
            return "Literal";
        case OPERATOR:
        case SPECIAL_CHARACTER:
            return "Operator";
        case PREPROCESSOR_DIRECTIVE:
            return "Preprocessor directive";
        default:
            return "Unknown";
    }
}

int main(int argc, char *argv[]) 
{
    int paren_stack[MAX_STACK_SIZE];
    int paren_top = -1;

    int curly_stack[MAX_STACK_SIZE];
    int curly_top = -1;

    int square_open_line = 0; //0 means no bracket currently open in current line
    int square_open = 0; // 1 if '[' is open

    if(argc < 2)
    {
        printf("Usage: ./lexical_analyser <c.file>\n");
        return 1;
    }
    printf("Open : %s : Success\n",argv[1]);
    printf("Parsing : %s : Started\n\n",argv[1]);

    initializeLexer(argv[1]);

    Token token;
    while ((token = getNextToken()).type != UNKNOWN) 
    {
        // Parentheses "()" validation
        if(strcmp(token.lexeme,"(") == 0)
        {
            if(paren_top < MAX_STACK_SIZE - 1)
            {
                paren_stack[++paren_top] = current_line;
            }
        }
        if(strcmp(token.lexeme,")") == 0)
        {
            if(paren_top >= 0)
            {
                paren_top--;
            }
            else
            {
                printf(COLOR_RED "Error [Line %d]:" COLOR_RESET "Unmatched closing parenthesis ')'\n",current_line);
            }
        }

        //Curly braces "{}" validation
        if(strcmp(token.lexeme,"{") == 0)
        {
            if(curly_top < MAX_STACK_SIZE-1)
            {
                curly_stack[++curly_top] = current_line;
            }
        }
        if(strcmp(token.lexeme,"}") == 0)
        {
            if(curly_top >= 0)
            {
                curly_top--;
            }
            else
            {
                printf(COLOR_RED "Error [Line %d]:" COLOR_RESET "Unmatched closing curly brace '}'\n",current_line);
            }
        }

        // validation for "[]"
        if(strcmp(token.lexeme,"[") == 0)
        {
            square_open = 1;
            square_open_line = current_line;
        }
        if(strcmp(token.lexeme,"]") == 0)
        {
            if(square_open == 1)
            {
                if(square_open_line != current_line)
                {
                    printf(COLOR_RED "Error [Line %d]:" COLOR_RESET "Square brackets '[' and ']' must be opened and closed on the same line\n",current_line);
                }
                //reset state after bracket is closed
                square_open = 0;
                square_open_line = 0;
            }
            else
            {
                printf(COLOR_RED "Error [Line %d]:" COLOR_RESET "Unmatched closing bracket ']'\n",current_line);
            }
            
        }
        if(token.type != ERROR)
        {
            printf("%-24s : %s\n", getTypeName(token.type), token.lexeme);
        }    
    }

    //End-of-file unclosed delimiters checks
    if(square_open == 1)
    {
        printf(COLOR_RED "Error [Line %d]:" COLOR_RESET "Unclosed square bracket '['\n",square_open_line);
    }
    while(paren_top >= 0)
    {
        printf(COLOR_RED "Error [Line %d]:" COLOR_RESET "Unclosed parenthesis '('\n",paren_stack[paren_top--]);
    }
    while(curly_top >= 0)
    {
        printf(COLOR_RED "Error [Line %d]:" COLOR_RESET "Unclosed curly brace '{'\n",curly_stack[curly_top--]);
    }


    printf("\nParsing : %s : Done\n",argv[1]);
    return 0;
}
