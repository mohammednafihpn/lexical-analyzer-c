#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include<stdlib.h>
#include "lexer.h"
static FILE *src_file = NULL;
int current_line = 1;
void initializeLexer(const char* filename)
{
    src_file = fopen(filename,"r");
    current_line = 1;
    if(src_file == NULL)
    {
        printf(COLOR_RED "Error: File '%s' does not exist or cannot be opened!\n", filename);
        exit(1);
    }
}
static const char* keywords[MAX_KEYWORDS] = {
    "int", "float", "return", "if", "else", "while", "for", "do", "break", "continue",
    "char", "double", "void", "switch", "case", "default", "const", "static", "sizeof", "struct"
};

static const char* operators = "+-*/%=!<>|&";
static const char* compound_operator[] = { 
        "==", "!=", "<=", ">=", "&&", "||", 
        "++", "--", "+=", "-=", "*=", "/=" };

static const char* specialCharacters = ",;{}()[]";
// Check for keywords
int isKeyword(const char* str)
{
    int i;
    for(i=0;i<MAX_KEYWORDS;i++)
    {
        if(strcmp(keywords[i],str) == 0)
        {
            return 1;
        } 
    }
    return 0;
}
// check for special Characters
int isSpecialCharacter(char ch)
{
    return (strchr(specialCharacters, ch) != NULL);
}
//check for constants
int isConstant(const char* str)
{
    int i = 0;
    int dotCount = 0;
    int digitCount = 0;
    if(str[0] == '\0')
    {
        return 0;
    }
    if(strcmp(str,".") == 0)
    {
        return 0;
    }
    while(str[i] != '\0')
    {
        if(str[i] == '.')
        {
            dotCount++;
            if(dotCount > 1)
            {
                return 0;
            }
        }
        else if(isdigit(str[i]))
        {
            digitCount++;
        }
        else
        {
            return 0;
        }
        i++;
    }
    return (digitCount > 0);
}
//check for Identifier
int isIdentifier(const char* str)
{
    if(str[0] == '\0')
    {
        return 0;
    }
    if(str[0] != '_' && !isalpha(str[0]))
    {
        return 0;
    }
    int i = 1; // since first ch can be '_' or character - so check from next only
    while(str[i] != '\0')
    {
        if(str[i] != '_' && !isalnum(str[i]))
        {
            return 0;
        }
        i++;
    }
    return 1;
}
int isOperator(const char* str)
{   
    int i;
    int count = sizeof(compound_operator)/sizeof(compound_operator[0]);
    int len = strlen(str);
    if(len == 1)
    {
        if(strchr(operators,str[0]) != NULL)
        {
            return 1;
        }
        return 0;
    }
    else if(len == 2)
    {
        for(i=0;i<count;i++)
        {
            if(strcmp(compound_operator[i],str) == 0)
            {
                return 1;
            } 
        }
        return 0;
    }
    return 0;   
}

int validateNumber(const char* str)
{
    //Binary validation
    if(str[0] == '0' &&(str[1] == 'b' || str[1] == 'B'))
    {   
        int i = 2;
        if (str[2] == '\0')
        {
            printf(COLOR_RED "Error [Line %d]:" COLOR_RESET "Invalid binary constant '%s'\n",current_line,str);
            return 0;
        }
        while(str[i] != '\0')
        {
            if( str[i] != '0' && str[i] != '1')
            {
                printf(COLOR_RED "Error [Line %d]:" COLOR_RESET "Invalid binary constant '%s'\n",current_line,str);
                return 0;
            }
            i++;
        }
        return 1;
    }
    //Hexadecimal Validation
    else if(str[0] == '0' && (str[1] == 'x' || str[1] == 'X'))
    {
        if (str[2] == '\0')
        {
            printf(COLOR_RED "Error [Line %d]:" COLOR_RESET "Invalid hexadecimal constant '%s'\n",current_line,str);
            return 0;
        }
        int i = 2;
        while(str[i] != '\0')
        {
            if(!isxdigit((unsigned char)str[i]))
            {
                printf(COLOR_RED "Error [Line %d]:" COLOR_RESET "Invalid hexadecimal constant '%s'\n",current_line,str);
                return 0;
            }
            i++;
        }
        return 1;
    }
    //octal validation - starts with '0' and not 0.5 floating number and contains 0 - 7
    else if(str[0] == '0' && str[1] != '\0' && str[1] != '.')
    {
        int i = 1;
        while(str[i] != '\0')
        {
            if(str[i] < '0' || str[i] > '7')
            {
                printf(COLOR_RED "Error [Line %d]:" COLOR_RESET "Invalid octal constant '%s'\n",current_line,str);
                return 0;
            }
            i++;;
        }
        return 1;
    }
    //Decimal validation starting with  number
    else
    {
        int i = 0;
        int dot_count = 0;
        int has_alpha = 0;
        while(str[i] != '\0')
        {
            if(str[i] == '.')
            {
                dot_count++;
            }
            if(isalpha((unsigned char)str[i]) || str[i] == '_')
            {
                has_alpha++;
            }
            i++;
        }
        if(has_alpha)
        {
            // shows error for 2age,123abc, etc.
            printf(COLOR_RED "Error [Line %d]:" COLOR_RESET "Variable should not start with a number / Invalid decimal constant '%s'\n", current_line, str);
            return 0;
        }
        if (dot_count > 1)
        {
            printf(COLOR_RED "Error [Line %d]:" COLOR_RESET "Invalid decimal constant (multiple dots) '%s'\n", current_line, str);
            return 0;
        }
        return 1;
    }
}

void categorizeToken(Token* token)
{
    if(isKeyword(token -> lexeme))
    {
        token -> type = KEYWORD;
        return;
    }
    else if(isOperator(token -> lexeme))
    {
        token -> type = OPERATOR;
        return;
    }
    else if(strlen(token->lexeme) == 1 && isSpecialCharacter(token->lexeme[0]))
    {
        token -> type = SPECIAL_CHARACTER;
        return;
    }
    else if(isConstant(token -> lexeme))
    {
        token -> type = CONSTANT;
        return;
    }
    else if(isIdentifier(token -> lexeme))
    {
        token -> type = IDENTIFIER;
        return;
    }
    else
    {
        token -> type = UNKNOWN;
        return;
    }
}


Token getNextToken()
{
    Token token;
    token.lexeme[0] = '\0';
    token.type = UNKNOWN;
    int ch;
    while((ch = fgetc(src_file)) != EOF)
    {
        // 1. White Space
        if(isspace(ch))
        {
            if(ch == '\n')
            {
                current_line++;
            }
            continue;
        }
        //2.Preprocessor Directive
        if (ch == '#')
        {
            int i = 0;
            token.lexeme[i++] = (char)ch;
            while((ch = fgetc(src_file)) != EOF && ch != '\n')
            {
                token.lexeme[i++] = (char)ch;
            }
            current_line++;
            token.lexeme[i] = '\0';
            token.type = PREPROCESSOR_DIRECTIVE; // Maps to preperocessor
            return token;
        }
        //3.Handle string literals
        if(ch == '"')
        {
            int i = 0;
            token.lexeme[i++] = (char)ch;
            while((ch = fgetc(src_file)) != EOF && ch != '"')
            {
                token.lexeme[i++] = (char)ch;
            }
            if (ch == '"')
            {
                token.lexeme[i++] = (char)ch;
            }
            token.lexeme[i] = '\0';
            token.type = CONSTANT; // Maps to literal in main.c
            return token;
        }
        //4.Comments an Divisor Operator
        if(ch == '/')
        {
            int next = fgetc(src_file);
            if(next == '/')
            {
                while((ch = fgetc(src_file)) != EOF && ch != '\n')
                {
                    continue; // skip comment 
                }
                current_line++;
            }
            else if(next == '*')
            {
                int prev = 0; // track the prvs charcater
                while((ch = fgetc(src_file)) != EOF)
                {
                    if(ch == '\n')
                    {
                        current_line++;
                    }
                    if(prev == '*' && ch == '/')
                    {
                        break;
                    }
                    prev = ch;
                }
                continue;
            }
            else
            {  
                ungetc(next,src_file);
                token.lexeme[0] = ch;
                token.lexeme[1] = '\0';
                categorizeToken(&token);
                return token;
            }
        }
        //5.Special Characters
        if(isSpecialCharacter((char)ch))
        {
            token.lexeme[0] = ch;
            token.lexeme[1] = '\0';
            categorizeToken(&token);
            return token;
        }
        //6.Identifiers & Keywords
        if(isalpha(ch) || ch == '_')
        {
            int i = 0;
            token.lexeme[i++] = (char)ch;
            while((ch = fgetc(src_file)) != EOF && (isalnum(ch) || ch == '_'))
            {
                token.lexeme[i++] = (char)ch;
            }
            ungetc(ch,src_file);
            token.lexeme[i] = '\0';
            categorizeToken(&token);
            return token;
        }
        //7.Constants / Numbers
        if(isdigit(ch))
        {
            int i = 0;
            token.lexeme[i++] = (char)ch;
            while((ch = fgetc(src_file)) != EOF && (isalnum(ch) || ch == '.'))
            {
                token.lexeme[i++] = (char)ch;
            }
            ungetc(ch,src_file); // Push back the last character
            token.lexeme[i] = '\0';

            if(validateNumber(token.lexeme))
            {
                token.type = CONSTANT;
            }
            else
            {
                token.type = ERROR;
            }
            return token;
        }
        //8.Operators
        if(strchr(operators,ch) != NULL)
        {
            token.lexeme[0] = ch;
            int next = fgetc(src_file);
            char candidate[3] = {(char)ch,(char)next,'\0'};
            if(isOperator(candidate))
            {
                token.lexeme[1] = next;
                token.lexeme[2] = '\0';
            }
            else
            {   
                ungetc(next,src_file);
                token.lexeme[1] = '\0';
            }
            categorizeToken(&token);
            return token;
        }
    }
    token.type = UNKNOWN;
    return token;
}