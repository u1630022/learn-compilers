calc: grammar.y grammar.tab.h lex.c lex.h
	@bison grammar.y
	@gcc grammar.tab.c lex.c -o calc -lm

grammar.tab.h: grammar.y
	@bison -d grammar.y
