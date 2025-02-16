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
4. Prosty kalkulator - kalkulator, który dla zadanej formuły w postaci postfiksowej obliczy wynik, posiada obsługę błędów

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

### Lista 3.

Zadania pomagają w opanowaniu zalezności między lexerem, a parserem.

1. Z pomoca narzędzi **Flex** i **Bison** napisać kalkulator, który w ciele GF(1234577) zmieni wyrażenie z postaci infiksowej na postfiksową, dokona korekcji liczb w obrębie ciała skończonego i poda wynik. 
2. Treść zadania identyczna jak w punkcie powyżej, jednak należy użyć innych narzędzi w połączeniu z innymi językami programowania, np: alex, happy (Haskell) albo ocamllex, ocamlyacc (OCaml). Na tej liście wybrałem **pythona** z biblioteką **SLY**

Uruchamianie programów:

```
# zadanie 1.
make
./calc
make clean

# zadanie 2.
python3 calc.py
```

Przykładowa sesja w obu programach:

```
> help
help
-> [INFO] Available commands:
    exit            - Quit the program
    help            - Show this help message
    set_order N     - Set the Galois Field order to N
    [expression]    - Calculate the value of the expression

> 2 + 2
2+2
-> [converted] : 2 2 +
----> [result] : 4

> 2 + 3 * ( 4 - 5 )
2+3*(4-5)
-> [converted] : 2 3 4 5 - * +
----> [result] : 1234576

> 2 ^ 100
2^100
-> [converted] : 2 100 ^
----> [result] : 295422

> 2 * ( 2 + 3
2*(2+3
-> [SYNTAX ERROR]

> 123 / 0
123/0
-> [converted] : 123 0 /
-> [SEMANTIC ERROR] Cannot invert 0 (mod 1234577)

> set_order 10
set_order10
-> [INFO] Galois Field order set to 10.

> 6 + 6
6+6
-> [converted] : 6 6 +
----> [result] : 2

> -1
-1
-> [converted] : 1 ~
----> [result] : 9

> exit
```

### Lista 4.

Projekt prostego kompilatora dla języka gLang. Kompilator przyjmuje plik z kodem zgodnym z podaną gramatyką. Kodem wynikowym jest kod maszynowy na maszynę wirtualną zgodny z podaną sepcyfikacją.

```
# kompilacja
make

# uruchamianie
./kompilator <plik wejściowy> <plik wyjściowy>
```

Wymagania:

- Ubuntu
- flex 2.6.4
- bison (GNU Bison) 3.8.2
- g++ 11.4.0

## Testy

Jeżeli do danego zadania przewidzane sa oficjalne testy, to znajdują się onae w plikach formatu **"of_LA_ZB_C.*"**, gdzie A = numer listy, B = numer zadania, jeśli więcej plików testowych, to C = numer testu. Przykładowo, jeśli zadanie 2. z listy 3. przyjmuje plik źródłowy języka c++, to pierwszy test do tego zadania ma postać **"of_L2_Z3_1.cpp"**.