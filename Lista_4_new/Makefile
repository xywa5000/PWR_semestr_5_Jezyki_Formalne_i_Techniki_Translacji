CC = g++
FLAGS = -std=c++17 --pedantic -Wall -Wextra

all: kompilator

kompilator: parser.o lexer.o ast_tree.o
	$(CC) $(FLAGS) -o kompilator parser.o lexer.o ast_tree.o

ast_tree.o: ast_tree.cpp
	$(CC) $(FLAGS) -c ast_tree.cpp

lexer.o: lexer.c	
	$(CC) $(FLAGS) -c lexer.c

parser.o: parser.tab.c
	$(CC) $(FLAGS) -c parser.tab.c -o parser.o

lexer.c: lexer.l
	flex -o lexer.c lexer.l

parser.tab.c: parser.y
	bison -d parser.y

clean:
	rm -f *.o *~ *.c *.tab.c *.tab.h
	rm -f kompilator