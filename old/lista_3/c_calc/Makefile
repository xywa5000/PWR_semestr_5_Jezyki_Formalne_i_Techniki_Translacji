program: lex.yy.c gram.tab.c header.h
	gcc -o program lex.yy.c gram.tab.c -lfl -lm

lex.yy.c: lex.l
	flex lex.l

gram.tab.c: gram.y
	bison -d gram.y

clean:
	rm -f program lex.yy.c gram.tab.c gram.tab.h
