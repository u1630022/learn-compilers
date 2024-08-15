.PHONY: run
.PHONY: clean

lang: grammar.y lexer.lex ast.c semantics.c
	@bison -H grammar.y
	@flex --header-file=lex.yy.h lexer.lex
	@gcc grammar.tab.c lex.yy.c ast.c semantics.c -g -o lang

run: lang
	@./lang

clean:
	@rm -f ./lang
	@rm -f ./grammar.tab.*
	@rm -f ./lex.yy.*
