from typing import Union


class GaloisField:
    
    @staticmethod
    def value(a: int, order: int):
        return a % order

    @staticmethod
    def add(a: int, b: int, order: int):
        return (a + b) % order

    @staticmethod
    def sub(a: int, b: int, order: int):
        return (order + (a - b) % order) % order

    @staticmethod
    def mul(a: int, b: int, order: int):
        return (a * b) % order

    @staticmethod
    def inv(a: int, order: int):
        t, new_t = 0, 1
        r, new_r = order, a

        while new_r:
            quotient = r // new_r
            t, new_t = new_t, t - quotient * new_t
            r, new_r = new_r, r - quotient * new_r

        if r > 1:
            return -1

        return t + order if t < 0 else t

    @staticmethod
    def div(a: int, b: int, order: int):
        if b == 0:
            return "invert of 0 does not exist"

        binv = GaloisField.inv(b, order)
        if binv < 0:
            return f"invert of {b} does not exist"

        return (a * binv) % order

    @staticmethod
    def pow(base: int, exponent: int, order: int):
        result = 1

        while exponent > 0:
            if exponent % 2:
                result = (result * base) % order
            base = (base * base) % order
            exponent //= 2

        return result
