%{
#include <stdio.h>
%}

%option noyywrap

%%

\"[^\"\\]*\"           { ECHO; }  // Pomiń stringi, w tym te z '--', uwzględniając escape
--.*                   { /* Pomiń komentarz (po '--') */ }
.|\n                   { ECHO; }  // Wypisz wszystkie inne znaki (np. normalny tekst)

%%

int main() {
    yylex();
    return 0;
}
