#include "galois_field.hpp"

#include <tuple>

namespace gf {

long long value(long long a, unsigned order) {
    return a % order;
}

long long add(long long a, long long b, unsigned order) {
    return (a + b) % order;
}

long long subtract(long long a, long long b, unsigned order) {
    return (order + (a - b) % order) % order;
}

long long multiply(long long a, long long b, unsigned order) {
    return (a * b) % order;
}

value_variant_type divide(long long a, long long b, unsigned order) {
    value_variant_type result;
    if (!b) {
        result.is_error = true;
        result.error_msg = "Cannot invert 0 (mod " + std::to_string(order) + ")";
        return result;
    }

    auto b_inverse = inverse(b, order);
    if (!b_inverse.has_value) {
        result.is_error = true;
        result.error_msg = "Cannot invert " + std::to_string(b) + " (mod " + std::to_string(order) + ")";
        return result;
    }

    result.is_error = false;
    result.value = (a * b_inverse.value) % order;
    return result;
}

long long power(long long base, long long exponent, unsigned order) {
    long long result = 1;

    while (exponent > 0) {
        if (exponent % 2)
            result = (result * base) % order;
        base = (base * base) % order;
        exponent /= 2;
    }

    return result;
}

inverse_result inverse(long long a, unsigned order) {
    long long t = 0, new_t = 1;
    long long r = order, new_r = a;

    while (new_r) {
        long long quotient = r / new_r;
        std::tie(t, new_t) = std::make_pair(new_t, t - quotient * new_t);
        std::tie(r, new_r) = std::make_pair(new_r, r - quotient * new_r);
    }

    inverse_result result;
    if (r > 1) {
        result.has_value = false;
        return result;
    }

    result.has_value = true;
    result.value = t < 0 ? t + order : t;
    return result;
}

} // namespace gf
