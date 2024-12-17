%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int line_count = 0;
int word_count = 0;

void process_line(char *line);
%}

%option noyywrap

%%

[[:space:]]*\n[[:space:]]*  { printf("\n"); line_count++; /* Usuń białe znaki z końca obecnej i początku następnej linii */ }
^[ \t]+                     { /* Usuń białe znaki na początku wiersza */ }
[ \t\v\f\r]+                { printf(" "); /* Zmień wiele białych znaków na jedną spację */ }
[^[:space:]]+               { ECHO; word_count++; /* Znajdź słowo, czlyli ciąg znakó oddzielony spacją */ }

%%

int main() {
    yylex();
    printf("\nLines: %d\nWords: %d\n", line_count + 1, word_count);
    return 0;
}
