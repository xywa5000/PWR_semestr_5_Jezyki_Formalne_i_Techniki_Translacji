%{
    /*Definition section */
    #include "header.h"
    char stackChar[100];
    char *scp;
    int stackNumber[100];
    int *snp;
    int result = 0;
    int error = 0;
    char wrongSymbol = ' ';
    int countNumbers = 0;
    #define push(sp, n) (*((sp)++) = (n))
    #define pop(sp) (*--(sp))
%}
  

%%
['+'|'\-'|'*'|'/'|'^'|'%']  {inputSymbol(yytext);}
['\-']?[0-9]*               {inputNumber(yytext);}
^\n                         {error = 4; handleInput();}
[\n]                        {handleInput();}
<<EOF>>                     {handleInput(); return EOF;}
[' '|\t]                    {fprintf(yyout, "%s", yytext);}
.                           {fprintf(yyout, "%s", yytext); wrongSymbol=yytext[0]; error = 2;}
end                         {exit(0);}
%%
  
#include <stdio.h>
#include <math.h>
#include <string.h>

int yywrap(){}

int inputNumber(char* input) {
    countNumbers++;
    fprintf(yyout, "%s", yytext); 
    int value = atoi(input);
    push(snp, value);
}
int inputSymbol(char* input) {
    fprintf(yyout, "%s", yytext); 
    char symbol = input[0];

    int a = pop(snp);
    int b = pop(snp);
    countNumbers--;

    if (countNumbers < 1) {
        error = 1;
    }
    
    if(symbol == '+') {
        push(snp, b+a);
    }
    else if(symbol == '-'){
        push(snp, b-a);
    }
    else if(symbol == '*'){
        push(snp, b*a);
    }
    else if(symbol == '/'){
        if (a == 0) {
            error = 3;
        }
        else {
            push(snp, b/a);
        }
    }
    else if(symbol == '^'){
        push(snp, (int)pow((double)b, (double)a));
    }
    else if(symbol == '%'){
        if (a == 0) {
            error = 3;
        }
        else {
            push(snp, b%a);
        }
    }
    else {
        printf("err!\n");
    }
}
int handleInput() {
    if (error == 1) {
        fprintf(yyout, "\nBłąd: za mała liczba argumentów\n");
        countNumbers = 0;
    }
    else if (error == 2) {
        fprintf(yyout, "\nBłąd: zły symbol \"%c\"\n", wrongSymbol);
        countNumbers = 0;
    }
    else if (error == 3) {
        fprintf(yyout, "\nBłąd: dzielenie przez zero\n");
        countNumbers = 0;
    }
    else if (error == 4) {
        fprintf(yyout, "\nBłąd: pusta linia\n");
        countNumbers = 0;
    }
    else {
        int value = pop(snp);
        int test = pop(snp);
        if (countNumbers > 1) {
            error = 1;
            fprintf(yyout, "\nBłąd: za mała liczba operatorów\n");
        }
        else {
            countNumbers = 0;
            fprintf(yyout, "\n = %d\n", value);
        }   
    }
    error = 0;
}

// driver code 
int main(int argc, char *argv[]) {

    yyin = stdin;
    yyout = stdout;

    scp = stackChar;
    snp = stackNumber;
    
    yylex();
    return 0;
}