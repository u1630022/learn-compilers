.PHONY: run
.PHONY: clean

lang: grammar.y lexer.lex
	@bison -H grammar.y
	@flex --header-file=lex.yy.h lexer.lex
	@gcc grammar.tab.c lex.yy.c -o lang

run: lang
	@./lang

clean:
	@rm ./lang
	@rm ./grammar.tab.*
	@rm ./lex.yy.*
