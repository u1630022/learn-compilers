calc: grammar.y grammar.tab.h lex.c lex.h symtab.c symtab.h
	@bison grammar.y
	@gcc grammar.tab.c lex.c symtab.c -g -o calc -lm

grammar.tab.h: grammar.y
	@bison -d grammar.y
