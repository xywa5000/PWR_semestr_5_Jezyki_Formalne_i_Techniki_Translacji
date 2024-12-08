from ply import lex, yacc

tokens = (
    'NUM',
    'SUB',
    'ADD',
    'MUL',
    'DIV',
    'MOD',
    'POW',
    'LBR',
    'RBR',
)

t_ignore = ' \t'

t_ADD = r'\+'
t_SUB = r'\-'
t_MUL = r'\*'
t_DIV = r'/'
t_MOD = r'\%'
t_POW = r'\^'
t_LBR = r'\('
t_RBR = r'\)'

size = 1234577

def t_NUM(t):
    r'[0-9]+'
    t.value = int(t.value)
    return t

def t_END(t):
    r'\n+'
    t.lexer.lineno += len(t.value)

def t_error(t):
    print("Invalid Token:", t.value[0])
    t.lexer.skip(1)

lexer = lex.lex()

precedence = (
    ('left', 'ADD', 'SUB'),
    ('left', 'MUL', 'DIV', 'MOD', 'POW'),
    ('left', 'LBR', 'RBR'),
    ('nonassoc', 'NEG'),
)

def normalize(p):
    return p % size if p >= size else p if p >= 0 else p + size

def normalize_power(p):
    new_size = size - 1
    return p % new_size if p >= new_size else p if p >= 0 else p + new_size

def p_add(p):
    'expr : expr ADD expr'
    p[0] = normalize(p[1] + p[3])
    print("+ ", end='')

def p_sub(p):
    'expr : expr SUB expr'
    p[0] = normalize(p[1] - p[3])
    print("- ", end='')

def p_mul(p):
    'expr : expr MUL expr'
    p[0] = normalize(p[1] * p[3])
    print("* ", end='')

def p_div(p):
    'expr : expr DIV expr'
    print("/ ", end='')
    for i in range(size - 2):
        if normalize(i * p[3]) == p[1]:
            p[0] = i

def p_mod(p):
    'expr : expr MOD expr'
    p[0] = normalize(p[1] % p[3])
    print("% ", end='')

def p_pow(p):
    'expr : expr POW expp'
    power = p[3]
    new_size = size - 1
    power = power % new_size if power >= new_size else power
    power = power + new_size if power < 0 else power
    p[0] = normalize(pow(p[1], power))
    print("^ ", end='')

def p_br(p):
    'expr : LBR expr RBR'
    p[0] = p[2]

def p_expr_num(p):
    'expr : NUM'
    p[0] = normalize(p[1])
    print(p[0], end=' ')

def p_expr_neg(p):
    'expr : SUB expn %prec NEG'
    p[0] = normalize(-p[2])
    print(p[0], end=' ')

def p_expr_neg_num(p):
    'expn : NUM'
    p[0] = normalize(p[1])

def p_expr_neg_br(p):
    'expn : LBR expr RBR'
    p[0] = p[2]

def p_add_power(p):
    'expp : expp ADD expp'
    p[0] = normalize_power(p[1] + p[3])
    print("+ ", end='')

def p_sub_power(p):
    'expp : expp SUB expp'
    p[0] = normalize_power(p[1] - p[3])
    print("- ", end='')

def p_mul_power(p):
    'expp : expp MUL expp'
    p[0] = normalize_power(p[1] * p[3])
    print("* ", end='')

def p_div_power(p):
    'expp : expp DIV expp'
    print("/ ", end='')
    for i in range(size - 2):
        if normalize(i * p[3]) == p[1]:
            p[0] = i

def p_mod_power(p):
    'expp : expp MOD expp'
    p[0] = normalize_power(p[1] % p[3])
    print("% ", end='')

def p_br_power(p):
    'expp : LBR expp RBR'
    p[0] = p[2]

def p_expr_neg_power(p):
    'expp : SUB exppn %prec NEG'
    p[0] = -p[2]
    print(p[0], end=' ')

def p_expr_num_power_neg(p):
    'exppn : NUM'
    p[0] = p[1]

def p_expr_num_power(p):
    'expp : NUM'
    p[0] = p[1]
    print(normalize_power(p[1]), end=' ')

def p_error(p):
    print("Syntax error in input!")
    print(p)

parser = yacc.yacc()

while 1:
    res = parser.parse(input())
    print()
    print(' = ', end='')
    print(res)
