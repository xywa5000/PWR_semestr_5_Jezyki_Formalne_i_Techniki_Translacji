%code {
#include <iostream>
#include "galois_field.hpp"

constexpr unsigned gf_order = 1234577;
constexpr unsigned gf_exp_order = gf_order - 1;
std::string input_marker = "> ";

std::string rpn_expression;
std::string error_msg;
unsigned order;
void reset_expr();

extern int yylex();
extern int yyparse();
int yyerror(const char *s);
}

%union {
    long long val;  // Zmieniamy z gf::value_type na long long
}

%type <val> value expression exponent_value exponent

%token <val> NUMBER
%token EOL EXIT SYNTAX_ERROR

%left '+' '-'
%left '*' '/'
%precedence NEGATION
%right '^'

%%

input:
    %empty { std::cout << input_marker; }
    | input line
    ;

line:
    EOL { std::cout << std::endl << input_marker; }
    | expression EOL {
        std::cout << "|-> [rpn] : " << rpn_expression << std::endl;
        if (error_msg != "") {
            std::cout << "|-> [SEMANTIC ERROR] " << error_msg << std::endl;
        }
        else {
            std::cout << "|-> [result] : " << $1 << std::endl;
        }

        reset_expr();
        std::cout << std::endl << input_marker;
    }
    | EXIT EOL { std::exit(0); }
    | error EOL {
        std::cout << "|-> [SYNTAX ERROR]" << std::endl;
        reset_expr();
        std::cout << std::endl << input_marker;
    }

value:
    NUMBER { $$ = $1; }  // Zmieniamy na long long
    ;

expression:
    value {
        rpn_expression += std::to_string($1) + ' ';
        $$ = $1;
    }
    | '(' expression ')' { $$ = $2; }
    | '-' expression %prec NEGATION {
        rpn_expression += "~ ";
        $$ = gf::subtract(0, $2, gf_order);  // Wywołanie gf::subtract
    }
    | expression '+' expression {
        rpn_expression += "+ ";
        $$ = gf::add($1, $3, gf_order);  // Wywołanie gf::add
    }
    | expression '-' expression {
        rpn_expression += "- ";
        $$ = gf::subtract($1, $3, gf_order);  // Wywołanie gf::subtract
    }
    | expression '*' expression {
        rpn_expression += "* ";
        $$ = gf::multiply($1, $3, gf_order);  // Wywołanie gf::multiply
    }
    | expression '/' expression {
        rpn_expression += "/ ";

        gf::value_variant_type result = gf::divide($1, $3, gf_order);  // Zmieniamy do gf::divide
        if (!result.is_error)
            $$ = result.value;
        else
            error_msg = result.error_msg;
    }
    | expression '^' exponent {
        rpn_expression += "^ ";
        $$ = gf::power($1, $3, gf_order);  // Wywołanie gf::power
    }

exponent_value:
    NUMBER { $$ = $1; }  // Zmieniamy na long long
    ;

exponent:
    exponent_value {
        rpn_expression += std::to_string($1) + ' ';
        $$ = $1;
    }
    | '(' exponent ')' { $$ = $2; }
    | '-' exponent %prec NEGATION {
        rpn_expression += "~ ";
        $$ = gf::subtract(0, $2, gf_exp_order);  // Wywołanie gf::subtract
    }
    | exponent '+' exponent {
        rpn_expression += "+ ";
        $$ = gf::add($1, $3, gf_exp_order);  // Wywołanie gf::add
    }
    | exponent '-' exponent {
        rpn_expression += "- ";
        $$ = gf::subtract($1, $3, gf_exp_order);  // Wywołanie gf::subtract
    }
    | exponent '*' exponent {
        rpn_expression += "* ";
        $$ = gf::multiply($1, $3, gf_exp_order);  // Wywołanie gf::multiply
    }
    | exponent '/' exponent {
        rpn_expression += "/ ";

        gf::value_variant_type result = gf::divide($1, $3, gf_exp_order);  // Zmieniamy do gf::divide
        if (!result.is_error)
            $$ = result.value;
        else
            error_msg = result.error_msg;
    }

%%

void reset_expr() {
    rpn_expression = "";
    error_msg = "";
}

int yyerror(const char* s) {
    return 1;
}

int main(void) {
    reset_expr();

    yyparse();

    return 0;
}
