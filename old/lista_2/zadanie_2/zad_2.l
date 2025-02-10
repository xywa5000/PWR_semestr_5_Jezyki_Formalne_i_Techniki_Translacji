%{
#include "header.h"
#include <string.h>

int xmlDeclaration = 0;
int attributeCount = 0;
int stringCount = 0;
%}

%x COMMENT
%x STR
%x CDATA

%%
\<!--           BEGIN(COMMENT);
<COMMENT>{
    .*(-->.*<!--)+.*-->   {BEGIN(INITIAL); handleMultiple(yytext); }
    .*(-->)+.*-->         {BEGIN(INITIAL); handleMultiple(yytext); }
    .*--.*-->             {BEGIN(INITIAL); handleInvalidComment(yytext); }
    .*--->                {BEGIN(INITIAL); handleInvalidComment(yytext); }
    .*-->                 {BEGIN(INITIAL); }
}

\"              {ECHO; BEGIN(STR);}
<STR>{
    [^\""]      ECHO;
    \"          {ECHO; BEGIN(INITIAL);}
}

\<!\[CDATA      {ECHO; BEGIN(CDATA);}
<CDATA>{
    \n|.        ECHO;
    ]>          {ECHO; BEGIN(INITIAL);}
}
%%

int handleMultiple(char* text) {
    for (int i = 2; i < strlen(text); i++) {
        if (text[i-2] == '-' && text[i-1] == '-' && text[i] == '>') {
            char temp[100] = "";
            i++;
            int j = i;
            for (; j < strlen(text); j++) {
                if (text[j-3] == '<' && text[j-2] == '!' && text[j-1] == '-' && text[j] == '-') {
                    temp[j-i-3] = '\0';
                    break;
                } else {
                    temp[j-i] = text[j];
                }
            }
            i = j;
            fprintf(yyout, "%s", temp);
        }
    }
}

int handleInvalidComment(char* text) {
    fprintf(yyout, "%s", "<!--");
    ECHO;
    BEGIN(INITIAL);
    printf("Invalid comment: %s\n", text);
}

int yywrap() {}

// Driver code
int main(int argc, char *argv[]) {
    if (argc > 2) {
        yyin = fopen(argv[1], "r");
        yyout = fopen(argv[2], "w");
    } else {
        fprintf(stderr, "Invalid input! Usage: ./zad_2 <input_file> <output_file>\n");
        return 1;
    }

    yylex();
    return 0;
}
