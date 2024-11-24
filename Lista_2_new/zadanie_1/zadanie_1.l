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

\n[ \t]*\n          { /* Zamień na pojedyncze zakończenie linii */ printf("\n"); }
^[ \t]+             { /* Usuń białe znaki na początku wiersza */ }
[ \t]+$             { /* Usuń białe znaki na końcu wiersza */ }
.*[^ \t\n]          { process_line(yytext); } /* Przetwórz linię, jeśli nie jest pusta */
^[ \t]*$            { /* Usuń puste linie - nie rób nic */ }

%%

void process_line(char *line) {
    char buffer[1024]; // Bufor na przetworzony tekst
    int i = 0, j = 0;  // `i` - indeks do odczytu z wejścia, `j` - indeks do zapisu w buforze
    int in_word = 0;   // Flaga wskazująca, czy aktualnie przetwarzamy nowe słowo

    line_count++; // Zliczanie liczby linii

    // Pomiń wszystkie spacje i tabulatory na początku wiersza
    while (line[i] == ' ' || line[i] == '\t') {
        i++;
    }

    // Przetwarzanie znaków w linii
    while (line[i] != '\0') {
        if (line[i] == ' ' || line[i] == '\t') {
            // Jeśli to białe znaki, zamień ciąg spacji/tabulatorów na jedną spację
            if (j == 0 || buffer[j - 1] != ' ') {
                buffer[j++] = ' ';
            }
        } else {
            // Dodaj znak do bufora
            buffer[j++] = line[i];

            // Rozpoczęcie nowego słowa
            if (!in_word) {
                in_word = 1;
                word_count++; // Zliczanie słów
            }
        }

        // Jeśli znak nie jest biały, resetuj flagę in_word
        if (line[i] != ' ' && line[i] != '\t') {
            in_word = 0;
        }

        i++; // Przesunięcie indeksu wejściowego
    }

    // Usuń spację na końcu wiersza, jeśli istnieje
    if (j > 0 && buffer[j - 1] == ' ') {
        j--;
    }

    buffer[j] = '\0'; // Zakończenie ciągu znaków

    printf("%s", buffer); // Wypisanie przetworzonej linii
    //printf("%s\n", buffer); // Wypisanie przetworzonej linii
}


int main() {
    yylex();
    printf("\nLines: %d\nWords: %d\n", line_count, word_count);
    return 0;
}
