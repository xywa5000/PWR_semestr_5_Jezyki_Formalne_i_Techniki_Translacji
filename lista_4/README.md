# Języki Formalne i Techniki Translacji

Języki Formalne i Techniki Translacji

Luty 2025, PWR

Krzysztof Dobrucki, 268507

# Lista 4. - Kompilator

Projekt prostego kompilatora dla języka gLang. Kompilator przyjmuje plik z kodem zgodnym z podaną gramatyką (plik: labor4.pdf). Kodem wynikowym jest kod maszynowy na maszynę wirtualną zgodny z podaną sepcyfikacją.

## Zawartość folderu

### compiler

Folder zawierający pliki źródłowe napisanego kompilatora. Dokładne wyjaśnienie w pliku **readme** w folderze **compiler**.

### maszyna wirtualna

Maszyna wirtualna dostarczona przez prowadzącego zajęcia - dr Macieja Gębalę. Wszelkie szczegóły w pliku **readme** w folderze **maszyna wirtualna**.

### tests_custom

Zestaw autorskich testów tworzonych podczas pisania kodu kompilatora, aby na bieżąco sprawdzać sposoób działania.

### tests_official

Zestaw oficjalnych testów dostarczonych przez prowadzącego zajęcia - dr Macieja Gębalę.

### labor4.pdf

Specyfikacja języka gLang (gramatyka, operacje, itp.) oraz specyfkacja maszyny wirtualnej na którą ma być uruchamiany kod wynikowy po kompilacji.

## Uruchamianie

Kompilator:

```
# kompilacja
make

# uruchamianie
./kompilator <plik wejściowy> <plik wyjściowy>

# uruchamianie w trybie wypisywania szczegółów
./kompilator <plik wejściowy> <plik wyjściowy> --details
```

Maszyna wirtualna:

```
# kompilacja
make

# uruchamianie
./maszyna-wirtualna <plik wejściowy>
```

## Wymagania

- Ubuntu
- flex 2.6.4
- bison (GNU Bison) 3.8.2
- g++ 11.4.0

Uwaga pojawiają się błędy przy próbie kompilacji z użyciem g++ w wersji 13.0.0 i wyższych.