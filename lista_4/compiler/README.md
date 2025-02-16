# Kompilator

Języki Formalne i Techniki Translacji

Luty 2025, PWR

Krzysztof Dobrucki, 268507

## Pliki

(w porządku alfabetycznym)

### ast_tree

Pliki *.hpp i *.cpp zawierające strukturę klas do tworzenia AST.

### code_generator

Pliki *.hpp i *.cpp zawierające funkcje do generowania kodu pośredniego i finalnego.

### inout

Pliki *.hpp i *.cpp zawierające funkcje obsługujące wejście i wyjście.

### lexer.l

Plik zawierający reguły lexera.

### Makefile

Plik do kompilacji kompilatora.

### memory_allocator

Pliki *.hpp i *.cpp zawierające funkcje do zarządzania pamięcią podczas analizy.

### memory_array

Pliki *.hpp i *.cpp zawierające funkcje do zarządzania pamięcią podczas tworzenia kodu maszynowego.

### parser.y

Plik zawierający reguły podanej gramatyki oraz funkcję main().

### README.md

Plik z opisem.

### semantic_analyser

Pliki *.hpp i *.cpp zawierające funkcje do analizy semantycznej.

## Uruchamianie

- Kompilacja za pomocą **make**.
- Uruchamianie **./kompilator <nazwa pliku wejściowego> <nazwa pliku wyjściowego>**

## Wymagania

- Ubuntu
- flex 2.6.4
- bison (GNU Bison) 3.8.2
- g++ 11.4.0

