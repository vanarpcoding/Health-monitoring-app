#include <stdio.h>
#include <ctype.h>
#include <string.h>
#define MAX_LEN 100
#define MAX_SYMBOLS 100
char symbolTable[MAX_SYMBOLS][MAX_LEN];
int symbolCount = 0;
// === Keyword Check Using Nested if ===
int isKeyword(char token[], int len)
{
    if (len == 3 && token[0] == 'i')
    {
        if (token[1] == 'n')
        {
            if (token[2] == 't')
                return 1;
        }
    }
     if (len == 5 && token[0] == 's')
    {
        if (token[1] == 'c')
        {
            if (token[2] == 'a')
            {
             if(token[3]=='n')
             {
              if(token[4]=='f')
                return 1;
            }
        }
    }
    }
    if (len == 4 && token[0] == 'v')
    {
        if (token[1] == 'o')
        {
            if (token[2] == 'i')
            {
                if (token[3] == 'd')
                    return 1;
            }
        }
    }
    if (len == 6 && token[0] == 'r')
    {
        if (token[1] == 'e' && token[2] == 't' &&
            token[3] == 'u' && token[4] == 'r' &&
            token[5] == 'n')
            return 1;
    }
    if (len == 6 && token[0] == 'p')
    {
        if (token[1] == 'r' && token[2] == 'i' &&
            token[3] == 'n' && token[4] == 't' &&
            token[5] == 'f')
            return 1;
    }
    if (len == 4 && token[0] == 'm')
    {
        if (token[1] == 'a' && token[2] == 'i' &&
            token[3] == 'n')
            return 1;
    }
    if (len == 4 && token[0] == 'e')
    {
        if (token[1] == 'l' && token[2] == 's' &&
            token[3] == 'e')
            return 1;
    }
    if (len == 2 && token[0] == 'i')
    {
        if (token[1] == 'f')
            return 1;
    }
    return 0;
}
// === Symbol Table Lookup ===
int searchSymbol(char token[])
{
    for (int i = 0; i < symbolCount; i++)
    {
        int j = 0;
        while (token[j] != '\0' && symbolTable[i][j] != '\0')
        {
            if (token[j] != symbolTable[i][j])
                break;
            j++;
        }
        if (token[j] == '\0' && symbolTable[i][j] == '\0')
            return i;
    }
    return -1;
}
// === Add New Identifier to Symbol Table ===
int addSymbol(char token[])
{
    int j = 0;
    while (token[j] != '\0')
    {
        symbolTable[symbolCount][j] = token[j];
        j++;
    }
    symbolTable[symbolCount][j] = '\0';
    return symbolCount++;
}
// === Process Final Token: Keyword or Identifier ===
void processToken(char token[], int len)
{
    if (isKeyword(token, len))
    {
        printf("<keyword, %s>\n",token);
        
    }
    else
    {
        int idx = searchSymbol(token);
        if (idx == -1)
            idx = addSymbol(token);
        printf("<id, %d>\n", idx);
      
    }
}
// === Process a Single Line (DFA Logic) ===
void processBuffer(const char *line)
{
    int i = 0, t = 0;
    char ch, token[MAX_LEN];
    while ((ch = line[i]) != '\0')
    {
        // Skip whitespace
        if (isspace(ch))
        {
            i++;
            continue;
        }
        // Comments
        if (ch == '/' && line[i + 1] == '/')
            break;
        // Identifier / Keyword
        if (isalpha(ch) || ch == '_')
        {
            t = 0;
            while (isalnum(line[i]) || line[i] == '_')
            {
                token[t++] = line[i++];
            }
            token[t] = '\0';
            processToken(token, t);
        }
        // Numbers
        else if (isdigit(ch))
        {
            t = 0;
            int dot = 0;
            while (isdigit(line[i]) || line[i] == '.')
            {
                if (line[i] == '.')
                    dot++;
                token[t++] = line[i++];
            }
            token[t] = '\0';
            if (dot <= 1)
                printf("<constant, %s>\n", token);
        }
        // Character Literal
        else if (ch == '\'' && line[i + 2] == '\'')
        {
            printf("<character, %c>\n", line[i + 1]);
            i += 3;
        }
// String Literal
        else if (ch == '"')
        {
            i++;
            t = 0;
            while (line[i] != '"' && line[i] != '\0')
            {
                token[t++] = line[i++];
            }
            token[t] = '\0';
            printf("<string, %s>\n", token);
            if (line[i] == '"')
                i++;
        }
        // Operators
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' ||
                 ch == '=' || ch == '<' || ch == '>' || ch == '!')
        {
            if (line[i + 1] == '=' &&
                (ch == '=' || ch == '!' || ch == '<' || ch == '>'))
            {
                printf("<operator, %c%c>\n", ch, line[i + 1]);
                i += 2;
            }
            else
            {
                printf("<operator, %c>\n", ch);
                i++;
            }
        }
        // Separators
        else if (ch == '(' || ch == ')' || ch == '{' || ch == '}' ||
                 ch == '[' || ch == ']' || ch == ',' || ch == ';')
        {
            printf("<%c>\n", ch);
            i++;
        }
        // Unknown
        else
        {
            printf("[UNKNOWN] -> %c\n", ch);
            i++;
        }
    }
}
int main()
{
    FILE *file;
    char line[256];

    file = fopen("inputfile.txt", "r");
    if (!file)
    {
        printf("Error opening file.\n");
        return 1;
    }
    while (fgets(line, sizeof(line), file))
    {
        processBuffer(line); // Analyze each line
    }

    fclose(file);

    // Print final symbol table
    printf("\n Symbol Table:\n");
    for (int i = 0; i < symbolCount; i++)
    {
        printf("<id,%d> --> %s\n", i, symbolTable[i]);
    }

    return 0;
}