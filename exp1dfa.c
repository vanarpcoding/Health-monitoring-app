#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define BUFFER_SIZE 512
#define MAX_LEXEME  100

FILE *fp;
char buffer[BUFFER_SIZE];
int buf_pos = 0, buf_end = 0;

char ids[100][MAX_LEXEME];
int idCount = 0;

// ==== BUFFER I/O ====
int getChar() {
    if (buf_pos >= buf_end) {
        buf_end = fread(buffer, 1, BUFFER_SIZE, fp);
        buf_pos = 0;
        if (buf_end == 0) return EOF;
    }
    return buffer[buf_pos++];
}
void ungetChar() { if (buf_pos > 0) buf_pos--; }

int addID(const char *w) {
    for (int i = 0; i < idCount; i++)
        if (strcmp(ids[i], w) == 0) return i;
    strcpy(ids[idCount], w);
    return idCount++;
}
void lexer() {
    int c;
    char lexeme[MAX_LEXEME];
    int k, state;

    printf("Tokens:\n");

    while (1) {
        k = 0;
        state = 1; // start
        c = getChar();
        if (c == EOF) break;

        while (1) {
            switch (state) {

            // ==== START STATE ====
            case 1:
                if (isspace(c)) { c = getChar(); state = 1; }

                else if (c == '/') {
                    int next = getChar();
                    if (next == '/') { // single-line
                        while ((c = getChar()) != '\n' && c != EOF);
                        state = 999; // skip
                    }
                    else if (next == '*') { // multi-line
                        int prev = 0;
                        while ((c = getChar()) != EOF) {
                            if (prev == '*' && c == '/') break;
                            prev = c;
                        }
                        state = 999;
                    }
                    else { // just '/'
                        ungetChar();
                        printf("<%c> ", '/');
                        state = 999;
                    }
                }

                else if (isdigit(c)) { lexeme[k++] = c; c = getChar(); state = 200; }

                else if (c == '"') { // string literal
                    lexeme[k++] = c;
                    c = getChar();
                    while (c != EOF && c != '"') { lexeme[k++] = c; c = getChar(); }
                    if (c == '"') lexeme[k++] = c;
                    lexeme[k] = '\0';
                    printf("<string,%s> ", lexeme);
                    state = 999;
                }

                else if (isalpha(c) || c == '_') {
                    lexeme[k++] = c;
                    switch (c) {
                        case 'i': c = getChar(); state = 10; break; // int, if
                        case 'c': c = getChar(); state = 20; break; // char
                        case 'f': c = getChar(); state = 30; break; // float, for
                        case 'e': c = getChar(); state = 40; break; // else
                        case 'w': c = getChar(); state = 50; break; // while
                        case 'r': c = getChar(); state = 60; break; // return
                        case 'v': c = getChar(); state = 70; break; // void
                        case 'm': c = getChar(); state = 80; break; // main
                        case 'p': c = getChar(); state = 90; break; // printf
                        case 's': c = getChar(); state = 100; break; // scanf
                        default:  c = getChar(); state = 150; break; // id
                    }
                }

                else if (c=='+'||c=='-'||c=='*'||c=='='||c=='<'||c=='>'||c=='!') {
                    char first = c;
                    int next = getChar();
                    if ((first=='='||first=='!'||first=='<'||first=='>') && next=='=')
                        printf("<%c%c> ", first,next);
                    else { ungetChar(); printf("<%c> ", first); }
                    state = 999;
                }
                else if (c=='('||c==')'||c=='{'||c=='}'||c=='['||c==']'||c==';'||c==',') {
                    printf("<%c> ", c);
                    state = 999;
                }
                else { state = 999; }
                break;

            // ==== Keyword / Identifier states ====
            // 'i' : int / if
            case 10:
                if (c=='n') { lexeme[k++] = c; c=getChar(); state=11; }
                else if (c=='f') { lexeme[k++] = c; c=getChar(); state=14; }
                else { state=150; }
                break;
            case 11:
                if (c=='t') { lexeme[k++] = c; c=getChar(); state=12; } 
                else { state=150; }
                break;
            case 12:
                if (!isalnum(c) && c!='_') { lexeme[k]='\0'; printf("<int> "); ungetChar(); state=999; }
                else state=150;
                break;
            case 14:
                if (!isalnum(c) && c!='_') { lexeme[k]='\0'; printf("<if> "); ungetChar(); state=999; }
                else state=150;
                break;

            // 'c' : char
            case 20:
                if (c=='h'){ lexeme[k++]=c; c=getChar(); state=21; } else state=150; break;
            case 21:
                if (c=='a'){ lexeme[k++]=c; c=getChar(); state=22; } else state=150; break;
            case 22:
                if (c=='r'){ lexeme[k++]=c; c=getChar(); state=23; } else state=150; break;
            case 23:
                if (!isalnum(c) && c!='_'){ lexeme[k]='\0'; printf("<char> "); ungetChar(); state=999; }
                else state=150;
                break;

            // 'f' : float / for
            case 30:
                if (c=='l'){ lexeme[k++]=c; c=getChar(); state=31; }
                else if (c=='o'){ lexeme[k++]=c; c=getChar(); state=35; }
                else state=150;
                break;
            case 31:
                if (c=='o'){ lexeme[k++]=c; c=getChar(); state=32; } else state=150; break;
            case 32:
                if (c=='a'){ lexeme[k++]=c; c=getChar(); state=33; } else state=150; break;
            case 33:
                if (c=='t'){ lexeme[k++]=c; c=getChar(); state=34; } else state=150; break;
            case 34:
                if (!isalnum(c)&&c!='_'){ lexeme[k]='\0'; printf("<float> "); ungetChar(); state=999; } else state=150; break;
            case 35:
                if (c=='r'){ lexeme[k++]=c; c=getChar(); state=36; } else state=150; break;
            case 36:
                if (!isalnum(c)&&c!='_'){ lexeme[k]='\0'; printf("<for> "); ungetChar(); state=999; } else state=150; break;

            // 'e' : else
            case 40:
                if (c=='l'){ lexeme[k++]=c; c=getChar(); state=41; } else state=150; break;
            case 41:
                if (c=='s'){ lexeme[k++]=c; c=getChar(); state=42; } else state=150; break;
            case 42:
                if (c=='e'){ lexeme[k++]=c; c=getChar(); state=43; } else state=150; break;
            case 43:
                if (!isalnum(c)&&c!='_'){ lexeme[k]='\0'; printf("<else> "); ungetChar(); state=999; } else state=150; break;

            // 'w' : while
            case 50:
                if (c=='h'){ lexeme[k++]=c; c=getChar(); state=51; } else state=150; break;
            case 51:
                if (c=='i'){ lexeme[k++]=c; c=getChar(); state=52; } else state=150; break;
            case 52:
                if (c=='l'){ lexeme[k++]=c; c=getChar(); state=53; } else state=150; break;
            case 53:
                if (c=='e'){ lexeme[k++]=c; c=getChar(); state=54; } else state=150; break;
            case 54:
                if (!isalnum(c)&&c!='_'){ lexeme[k]='\0'; printf("<while> "); ungetChar(); state=999; } else state=150; break;

            // 'r' : return
            case 60:
                if (c=='e'){ lexeme[k++]=c; c=getChar(); state=61; } else state=150; break;
            case 61:
                if (c=='t'){ lexeme[k++]=c; c=getChar(); state=62; } else state=150; break;
            case 62:
                if (c=='u'){ lexeme[k++]=c; c=getChar(); state=63; } else state=150; break;
            case 63:
                if (c=='r'){ lexeme[k++]=c; c=getChar(); state=64; } else state=150; break;
            case 64:
                if (c=='n'){ lexeme[k++]=c; c=getChar(); state=65; } else state=150; break;
            case 65:
                if (!isalnum(c)&&c!='_'){ lexeme[k]='\0'; printf("<return> "); ungetChar(); state=999; } else state=150; break;

            // 'v' : void
            case 70:
                if (c=='o'){ lexeme[k++]=c; c=getChar(); state=71; } else state=150; break;
            case 71:
                if (c=='i'){ lexeme[k++]=c; c=getChar(); state=72; } else state=150; break;
            case 72:
                if (c=='d'){ lexeme[k++]=c; c=getChar(); state=73; } else state=150; break;
            case 73:
                if (!isalnum(c)&&c!='_'){ lexeme[k]='\0'; printf("<void> "); ungetChar(); state=999; } else state=150; break;

            // 'm' : main
            case 80:
                if (c=='a'){ lexeme[k++]=c; c=getChar(); state=81; } else state=150; break;
            case 81:
                if (c=='i'){ lexeme[k++]=c; c=getChar(); state=82; } else state=150; break;
            case 82:
                if (c=='n'){ lexeme[k++]=c; c=getChar(); state=83; } else state=150; break;
            case 83:
                if (!isalnum(c)&&c!='_'){ lexeme[k]='\0'; printf("<main> "); ungetChar(); state=999; } else state=150; break;

            // 'p' : printf
            case 90:
                if (c=='r'){ lexeme[k++]=c; c=getChar(); state=91; } else state=150; break;
            case 91:
                if (c=='i'){ lexeme[k++]=c; c=getChar(); state=92; } else state=150; break;
            case 92:
                if (c=='n'){ lexeme[k++]=c; c=getChar(); state=93; } else state=150; break;
            case 93:
                if (c=='t'){ lexeme[k++]=c; c=getChar(); state=94; } else state=150; break;
            case 94:
                if (c=='f'){ lexeme[k++]=c; c=getChar(); state=95; } else state=150; break;
            case 95:
                if (!isalnum(c)&&c!='_'){ lexeme[k]='\0'; printf("<printf> "); ungetChar(); state=999; } else state=150; break;

            // 's' : scanf
            case 100:
                if (c=='c'){ lexeme[k++]=c; c=getChar(); state=101; } else state=150; break;
            case 101:
                if (c=='a'){ lexeme[k++]=c; c=getChar(); state=102; } else state=150; break;
            case 102:
                if (c=='n'){ lexeme[k++]=c; c=getChar(); state=103; } else state=150; break;
            case 103:
                if (c=='f'){ lexeme[k++]=c; c=getChar(); state=104; } else state=150; break;
            case 104:
                if (!isalnum(c)&&c!='_'){ lexeme[k]='\0'; printf("<scanf> "); ungetChar(); state=999; } else state=150; break;

            // Generic ID
            case 150:
                while (isalnum(c) || c=='_') { lexeme[k++] = c; c=getChar(); }
                lexeme[k] = '\0';
                printf("<id,%d> ", addID(lexeme));
                ungetChar();
                state = 999;
                break;

            // Numbers
            case 200:
                while (isdigit(c)) { lexeme[k++] = c; c = getChar(); }
                lexeme[k] = '\0';
                printf("<num,%s> ", lexeme);
                ungetChar();
                state = 999;
                break;

            case 999:
                goto token_done;
            }
        }
token_done:
        ;
    }
}

int main() {
    fp = fopen("inputfile.txt", "r");
    if (!fp) { printf("Error opening file\n"); return 1; }

    lexer();

    printf("\n\nSymbol Table:\n");
    for (int i = 0; i < idCount; i++)
        printf("%d -> %s\n", i, ids[i]);

    fclose(fp);
    return 0;
}

