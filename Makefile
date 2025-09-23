.PHONY: run
.PHONY: clean
.PHONY: loops
.PHONY: exec

lang: grammar.y lexer.lex ast.c semantics.c ir.c x86.c
	@bison -H grammar.y
	@flex --header-file=lex.yy.h lexer.lex
	@gcc grammar.tab.c lex.yy.c ast.c semantics.c ir.c x86.c -g -o lang

challenge.s: challenge.c
	@gcc challenge.c -S

run: lang
	@./lang

loops: lang
	@cat cases/loops.cm | ./lang

exec: lang
	@cat cases/loops.cm | ./lang > /dev/null
	@as assembly.s
	@ld -dynamic-linker /lib64/ld-linux-x86-64.so.2 -lc -o prog a.out
	@./prog

clean:
	@rm -f ./lang
	@rm -f ./grammar.tab.*
	@rm -f ./lex.yy.*
	@rm -f ./prog
	@rm -f ./x86
	@rm -f ./*.o
	@rm -f ./*.s
	@rm -f ./*.out
