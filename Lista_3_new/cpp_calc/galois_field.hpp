#pragma once

#include <string>

namespace gf {

// Funkcje dla operacji prostych
long long value(long long a, unsigned order);
long long add(long long a, long long b, unsigned order);
long long subtract(long long a, long long b, unsigned order);
long long multiply(long long a, long long b, unsigned order);

// Struktura do przechowywania wyniku dzielenia z możliwością błędu
struct value_variant_type {
    bool is_error;         // Czy wynik to błąd
    long long value;       // Wartość liczby, jeśli brak błędu
    std::string error_msg; // Komunikat błędu, jeśli wystąpił
};

// Funkcje złożone
value_variant_type divide(long long a, long long b, unsigned order);
long long power(long long a, long long b, unsigned order);

// Funkcja pomocnicza do obliczania odwrotności
struct inverse_result {
    bool has_value;     // Czy odwrotność istnieje
    long long value;    // Wartość odwrotności (jeśli istnieje)
};
inverse_result inverse(long long a, unsigned order);

} // namespace gf
