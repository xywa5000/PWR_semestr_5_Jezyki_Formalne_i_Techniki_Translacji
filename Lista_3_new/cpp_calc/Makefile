all: bison flex
	g++ -o calc calc_lex.cpp calc_parser.cpp galois_field.cpp

bison:
	bison -d -o calc_parser.cpp calc.y

flex:
	flex -o calc_lex.cpp calc.lex

clean:
	rm -f calc calc_lex.cpp calc_parser.hpp calc_parser.cpp