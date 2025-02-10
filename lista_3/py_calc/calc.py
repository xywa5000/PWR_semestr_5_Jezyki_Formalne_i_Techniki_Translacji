import sys
from sly import Lexer
from sly import Parser
from galois_field import GaloisField as gf


class InfixCalcLexer(Lexer):
    tokens = {NUMBER, COMMENT}
    literals = {'(', ')', '+', '-', '*', '/', '^'}

    ignore = ' \t'

    @_(r'\d+')
    def NUMBER(self, token):
        token.value = int(token.value)
        return token

    COMMENT = r'\#.*'

    def error(self, _):
        self.index += 1


class InfixCalcParser(Parser):

    tokens = InfixCalcLexer.tokens
    precedence = (
        ('left', '+', '-'),
        ('left', '*', '/'),
        ('right', NEGATION),
        ('right', '^')
    )

    ORDER = 1234577
    EXPORDER = 1234576

    # result & error handlers
    _converted_expression = ''
    _error = ''
    _error_detected = False

    def reset_expr(self):
        self._converted_expression = ''
        self._error = ''
        self._error_detected = False

    def error(self, _):
        print('-> [SYNTAX ERROR]')
        self._error_detected = True
        self.reset_expr()


    @_('COMMENT')
    def line(self, _):
        pass

    @_('expression')
    def line(self, prod):
        if self._error_detected:
            return

        if self._converted_expression:
            if not self._error:
                print(f'-> [converted] : {self._converted_expression}')
                print(f'----> [result] : {prod.expression}')
            else:
                print(f'-> [SEMANTIC ERROR] : {self._error}')
        self.reset_expr()   

    # expression a*b
    @_('NUMBER')
    def expression(self, prod):
        value = gf.value(prod.NUMBER, self.ORDER)
        self._converted_expression += f'{value} '
        return value

    @_('"-" NUMBER %prec NEGATION')
    def expression(self, prod):
        value = gf.sub(0, prod.NUMBER, self.ORDER)
        self._converted_expression += f'{value} '
        return value

    @_('"(" expression ")"')
    def expression(self, prod):
        return prod.expression

    @_('"-" expression')
    def expression(self, prod):
        self._converted_expression += "~ "
        return gf.sub(0, prod.expression, self.ORDER)

    @_('expression "+" expression')
    def expression(self, prod):
        self._converted_expression += '+ '
        return gf.add(prod.expression0, prod.expression1, self.ORDER)

    @_('expression "-" expression')
    def expression(self, prod):
        self._converted_expression += '- '
        return gf.sub(prod.expression0, prod.expression1, self.ORDER)

    @_('expression "*" expression')
    def expression(self, prod):
        self._converted_expression += '* '
        return gf.mult(prod.expression0, prod.expression1, self.ORDER)

    @_('expression "/" expression')
    def expression(self, prod):
        self._converted_expression += '/ '
        result = gf.div(prod.expression0, prod.expression1, self.ORDER)
        if isinstance(result, int):
            return result
        self._error = result
        return 0

    @_('expression "^" exponent')
    def expression(self, prod):
        self._converted_expression += '^ '
        return gf.pow(prod.expression, prod.exponent, self.ORDER)

    # exponent a^b
    @_('NUMBER')
    def exponent(self, prod):
        value = gf.value(prod.NUMBER, self.EXPORDER)
        self._converted_expression += f'{value} '
        return value

    @_('"-" NUMBER %prec NEGATION')
    def exponent(self, prod):
        value = gf.sub(0, prod.NUMBER, self.EXPORDER)
        self._converted_expression += f'{value} '
        return value

    @_('"(" exponent ")"')
    def exponent(self, prod):
        return prod.exponent

    @_('"-" exponent')
    def exponent(self, prod):
        self._converted_expression += "~ "
        return gf.sub(0, prod.exponent, self.EXPORDER)

    @_('exponent "+" exponent')
    def exponent(self, prod):
        self._converted_expression += '+ '
        return gf.add(prod.exponent0, prod.exponent1, self.EXPORDER)

    @_('exponent "-" exponent')
    def exponent(self, prod):
        self._converted_expression += '- '
        return gf.sub(prod.exponent0, prod.exponent1, self.EXPORDER)

    @_('exponent "*" exponent')
    def exponent(self, prod):
        self._converted_expression += '* '
        return gf.mult(prod.exponent0, prod.exponent1, self.EXPORDER)

    @_('exponent "/" exponent')
    def exponent(self, prod):
        self._converted_expression += '/ '
        result = gf.div(prod.exponent0, prod.exponent1, self.EXPORDER)
        if isinstance(result, int):
            return result
        self._error = result
        return 0


def main():
    lexer = InfixCalcLexer()
    parser = InfixCalcParser()

    input_marker = '> '

    if len(sys.argv) < 2:
        while True:
            try:
                line = input(input_marker)
                if line.strip().lower() == "exit":
                    break
                print(line)
                parser.parse(lexer.tokenize(line))
            except EOFError:
                break
    else:
        with open(sys.argv[1], 'r') as input_file:
            lines = input_file.readlines()
            for line in lines:
                print(f'{input_marker}{line.strip()}')
                parser.parse(lexer.tokenize(line))
                print('\n')


if __name__ == '__main__':
    main()
