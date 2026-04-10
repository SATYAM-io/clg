#include <stdio.h>
#include <ctype.h>
#include <string.h>

char input[100], temp[20];
int i = 0, k, num = 1;

void printToken(char *lex, char *type) {
    printf("%d\t%-6s\t%s\n", num++, lex, type);
}

int main() {

    printf("Enter statement:\n");
    fgets(input, sizeof(input), stdin);

    printf("-----------------------------------\n");
    printf("No\tLexeme\tToken\n");
    printf("-----------------------------------\n");

    while (input[i] != '\0') {

        if (isspace(input[i])) { i++; continue; }

        /* Identifier / Keyword */
        if (isalpha(input[i])) {
            k = 0;
            while (isalnum(input[i]))
                temp[k++] = input[i++];
            temp[k] = '\0';

            if (!strcmp(temp,"if") || !strcmp(temp,"else"))
                printToken(temp,"KEYWORD");
            else if (!strcmp(temp,"and") || !strcmp(temp,"or") || !strcmp(temp,"not"))
                printToken(temp,"LOGICAL_KEYWORD");
            else
                printToken(temp,"IDENTIFIER");
        }

        /* Number */
        else if (isdigit(input[i])) {
            k = 0;
            while (isdigit(input[i]))
                temp[k++] = input[i++];
            temp[k] = '\0';
            printToken(temp,"NUMBER");
        }

        /* Operators */
        else if ((input[i]=='<'||input[i]=='>'||input[i]=='='||input[i]=='!') && input[i+1]=='=') {
            temp[0]=input[i]; temp[1]='='; temp[2]='\0';
            printToken(temp,"RELATIONAL_OPERATOR");
            i+=2;
        }
        else if (input[i]=='<'||input[i]=='>') {
            temp[0]=input[i]; temp[1]='\0';
            printToken(temp,"RELATIONAL_OPERATOR");
            i++;
        }
        else if (input[i]=='&'&&input[i+1]=='&') {
            printToken("&&","LOGICAL_OPERATOR"); i+=2;
        }
        else if (input[i]=='|'&&input[i+1]=='|') {
            printToken("||","LOGICAL_OPERATOR"); i+=2;
        }
        else if (input[i]=='(') {
            printToken("(","LEFT_PAREN"); i++;
        }
        else if (input[i]==')') {
            printToken(")","RIGHT_PAREN"); i++;
        }
        else {
            temp[0]=input[i]; temp[1]='\0';
            printToken(temp,"OTHER");
            i++;
        }
    }

    printf("-----------------------------------\n");
    return 0;
}

// example
// if (a >= 10 && b < 5)