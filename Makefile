titi = titi

all: $(titi)

$(titi): lexer.c parser.c src/titi_core.c
	cc -DPROJECT_NAME=\"$(titi)\" -I include lexer.c parser.c src/titi_core.c -lfl -o $(titi)

lexer.c: src/titi_lexer.l
	flex -o lexer.c src/titi_lexer.l

parser.c: src/titi_grammar.y
	bison -y -d src/titi_grammar.y -o parser.c

test: $(titi)
	./$(titi) < prompt > prompt.tmp
	diff prompt prompt.tmp
	rm prompt.tmp
	@echo "Round-trip successful!"

prompt: $(titi)
	@echo "--- # Titi Unix 0.1.5"
	@./$(titi)

boot: $(titi)
	./$(titi) --boot

idempotent: $(titi)
	./$(titi) --idempotent | ./$(titi)

test-suite: $(titi)
	PARSER=./$(titi) python3 run_tests.py

repl: $(titi)
	@./$(titi)

repl-py: $(titi)
	@chmod +x repl.py
	@./repl.py

repl-config: $(titi)
	@./$(titi) < repl.yaml

test-repl: $(titi)
	@python3 test_repl.py

test-nested: $(titi)
	@python3 test_nested.py

install-repl:
	@chmod +x repl.py
	@echo "#!/usr/bin/env python3" > /tmp/titi-repl
	@cat repl.py >> /tmp/titi-repl
	@chmod +x /tmp/titi-repl
	@echo "# REPL script prepared at /tmp/titi-repl"
	@echo "# To install system-wide: sudo mv /tmp/titi-repl /usr/local/bin/titi-repl"

clean:
	rm -f lexer.c parser.c parser.h *.o $(titi) stdout stderr
