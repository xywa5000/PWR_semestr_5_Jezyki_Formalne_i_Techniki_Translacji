CC = g++
FLAGS = -std=c++17 --pedantic -Wall -Wextra

all: kompilator

kompilator: parser.o lexer.o ast_tree.o memory_allocator.o semantic_analyser.o memory_array.o code_generator.o inout.o
	$(CC) $(FLAGS) -o kompilator parser.o lexer.o ast_tree.o memory_allocator.o semantic_analyser.o memory_array.o code_generator.o inout.o

inout.o: inout.cpp
	$(CC) $(FLAGS) -c inout.cpp

code_generator.o: code_generator.cpp
	$(CC) $(FLAGS) -c code_generator.cpp

memory_array.o: memory_array.cpp
	$(CC) $(FLAGS) -c memory_array.cpp

ast_tree.o: ast_tree.cpp
	$(CC) $(FLAGS) -c ast_tree.cpp

memory_allocator.o: memory_allocator.cpp
	$(CC) $(FLAGS) -c memory_allocator.cpp

semantic_analyser.o: semantic_analyser.cpp
	$(CC) $(FLAGS) -c semantic_analyser.cpp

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