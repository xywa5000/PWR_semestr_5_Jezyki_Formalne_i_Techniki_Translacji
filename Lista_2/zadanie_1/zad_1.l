%{
    /*Definition section */
    #include "header.h"
    int Numb_of_Words = 0;
    int Numb_of_Lines = 1;
    char lastWs = 'x';
    int lastWasWs = 0;
%}


%%
\n\n                        {}
^[\t' ']*[\n]               {}
^[\t' ']+                   {}
[\t' ']+$                   {}
^(?:[\t ]*(?:\r?\n|\r))+    {}
(\t|" ")+                   {lastWs = yytext[0]; lastWasWs = 1;}
[\n]                        {Numb_of_Lines++; fprintf(yyout, "%s", yytext);}
[a-zA-Z]+                   {checkWs(); Numb_of_Words++; fprintf(yyout, "%s", yytext);}
.                           {checkWs(); fprintf(yyout, "%s", yytext);}
%%
  
int yywrap(){}
  

int checkWs() {
    if (lastWasWs) {
        lastWasWs = 0;
        fprintf(yyout, " "); 
    }
}

// driver code 
int main(int argc, char *argv[])
{
  
    if (argc > 2) {
        yyin = fopen(argv[1], "r");
        yyout = fopen(argv[2], "w");
    }
    else {
        printf("invalid input! Usege: ./zad_1 <input_file> <output_file>\n");
        return 1;
    }
  

    yylex();

    printf("lines: %d\nwords: %d\n", Numb_of_Lines, Numb_of_Words);

    return 0;
}