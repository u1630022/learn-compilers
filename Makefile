.PHONY: run
.PHONY: clean

lang: grammar.y lexer.lex ast.c semantics.c ir.c
	@bison -H grammar.y
	@flex --header-file=lex.yy.h lexer.lex
	@gcc grammar.tab.c lex.yy.c ast.c semantics.c ir.c -g -o lang

x86: x86.h x86.c
	@gcc x86.c -g -o x86

challenge.s: challenge.c
	@gcc challenge.c -S

run: lang
	@./lang

clean:
	@rm -f ./lang
	@rm -f ./grammar.tab.*
	@rm -f ./lex.yy.*
	@rm -f ./prog
	@rm -f ./x86
	@rm -f ./*.o
	@rm -f ./*.s
	@rm -f ./*.out
