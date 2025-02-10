%code {
#include <iostream>
#include "galois_field.hpp"

unsigned gf_order = 1234577;
unsigned gf_exp_order = gf_order - 1;
std::string prompt = "> ";

std::string converted_expression;
std::string error_msg;
unsigned order;
void reset_expr();

extern int yylex();
extern int yyparse();
int yyerror(const char *s);
void set_order(unsigned new_order);
}

%union {
    long long val;
}

%type <val> value expression exponent_value exponent

%token <val> NUMBER
%token EOL EXIT SYNTAX_ERROR HELP
%token SET_ORDER

%left '+' '-'
%left '*' '/'
%precedence NEGATION
%right '^'

%%

input:
    %empty { std::cout << prompt; }
    | input line
    ;

line:
    EOL { std::cout << std::endl << prompt; }
    | HELP EOL {
        std::cout << "-> [INFO] Available commands:" << std::endl
                  << "    exit            - Quit the program" << std::endl
                  << "    help            - Show this help message" << std::endl
                  << "    set_order N     - Set the Galois Field order to N" << std::endl
                  << "    [expression]    - Calculate the value of the expression" << std::endl;
        std::cout << prompt;
    }
    | SET_ORDER NUMBER EOL {
        set_order($2);
        std::cout << "-> [INFO] Galois Field order set to " << gf_order << "." << std::endl;
        std::cout << prompt;
    }
    | expression EOL {
        std::cout << "-> [converted] : " << converted_expression << std::endl;
        if (error_msg != "") {
            std::cout << "-> [SEMANTIC ERROR] " << error_msg << std::endl;
        }
        else {
            std::cout << "----> [result] : " << $1 << std::endl;
        }

        reset_expr();
        std::cout << std::endl << prompt;
    }
    | EXIT EOL { std::exit(0); }
    | error EOL {
        std::cout << "-> [SYNTAX ERROR]" << std::endl;
        reset_expr();
        std::cout << std::endl << prompt;
    }

value:
    NUMBER { $$ = gf::value($1, gf_order); }
    ;

expression:
    value {
        converted_expression += std::to_string($1) + ' ';
        $$ = $1;
    }
    | '(' expression ')' { $$ = $2; }
    | '-' expression %prec NEGATION {
        converted_expression += "~ ";
        $$ = gf::subtract(0, $2, gf_order);
    }
    | expression '+' expression {
        converted_expression += "+ ";
        $$ = gf::add($1, $3, gf_order);
    }
    | expression '-' expression {
        converted_expression += "- ";
        $$ = gf::subtract($1, $3, gf_order);
    }
    | expression '*' expression {
        converted_expression += "* ";
        $$ = gf::multiply($1, $3, gf_order);
    }
    | expression '/' expression {
        converted_expression += "/ ";

        gf::value_variant_type result = gf::divide($1, $3, gf_order);
        if (!result.is_error)
            $$ = result.value;
        else
            error_msg = result.error_msg;
    }
    | expression '^' exponent {
        converted_expression += "^ ";
        $$ = gf::power($1, $3, gf_order);
    }

exponent_value:
    NUMBER { $$ = gf::value($1, gf_exp_order); }
    ;

exponent:
    exponent_value {
        converted_expression += std::to_string($1) + ' ';
        $$ = $1;
    }
    | '(' exponent ')' { $$ = $2; }
    | '-' exponent %prec NEGATION {
        converted_expression += "~ ";
        $$ = gf::subtract(0, $2, gf_exp_order);
    }
    | exponent '+' exponent {
        converted_expression += "+ ";
        $$ = gf::add($1, $3, gf_exp_order);
    }
    | exponent '-' exponent {
        converted_expression += "- ";
        $$ = gf::subtract($1, $3, gf_exp_order);
    }
    | exponent '*' exponent {
        converted_expression += "* ";
        $$ = gf::multiply($1, $3, gf_exp_order);
    }
    | exponent '/' exponent {
        converted_expression += "/ ";

        gf::value_variant_type result = gf::divide($1, $3, gf_exp_order);
        if (!result.is_error)
            $$ = result.value;
        else
            error_msg = result.error_msg;
    }

%%

void reset_expr() {
    converted_expression = "";
    error_msg = "";
}

void set_order(unsigned new_order) {
    gf_order = new_order;
    gf_exp_order = new_order - 1;
}

int yyerror(const char* s) {
    return 1;
}

int main(void) {
    reset_expr();

    yyparse();

    return 0;
}
