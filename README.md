# PWR_semestr_5_Jezyki_Formalne_i_Techniki_Translacji

## Listy Zadań

### Lista 1.

Dwa algorytmy wyszukujące wzorce w tekście:

- z wykorzystaniem automatów skończonych
- algorytm Knutha-Morrisa-Pratta

Uruchamianie programów:

```
# automat skończony
FA <wzorzec> <nazwa pliku>
# Knuth-Morris-Pratt
KMP <wzorzec> <nazwa pliku>
```

### Lista 2.

Zadania pomagające opnaować lexer **Flex**:

1. Formatowanie tekstu - znalezienie i usunięcie pustych linii, zmiana wielu białych znaków na dokładnie jedna spację
2. Usuwanie komentarzy - usuwanie komentarzy z plików źródłowych języka ada
3. Usuwanie komentarzy - usuwanie komentarzy z plików źródłowych języka C++, możliwość zostawienia komentarzy doxygen
4. Prosty kalkulator - kalkulator, który dla zadanej formuły w postaci postfixowej obliczy wynik, posiada obsługę błędów

Uruchamianie programów:

```
# zadanie 1.
make
./zadanie_1 < test.txt > wynik.txt
make clean

# zadanie 2.
make
./zadanie_2 < test.adb > wynik.adb
make clean

# zadanie 3.
make
./zadanie_3 ./test.cpp ./wynik.cpp -{'doc' albo 'ndoc'}
make clean

# zadanie 4.
make
./zadanie_4
> 2 2 +
> 3 5 - 6 +
> exit
make clean
```