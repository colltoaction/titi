TITI = $(notdir $(CURDIR))
CC = cc
LEX = flex
YACC = bison
BOOT_EXTRACT = ./boot_extract
GEN = gen
CFLAGS = -Wall -Wextra -Werror -pedantic -std=c11 -D_POSIX_C_SOURCE=200809L \
         -I. -I./src -I./src/core -I./src/yaml -I./src/json -I./src/lisp -I./src/make -I./$(GEN)


# Primary targets
all: $(TITI)

# Bootstrapping the extractor
$(BOOT_EXTRACT): src/boot_extract.c
	$(CC) src/boot_extract.c -o $(BOOT_EXTRACT)

# Generated directory
$(GEN):
	mkdir -p $(GEN)

# Node generation
$(GEN)/node.h: lib/node.yaml $(BOOT_EXTRACT) src/core/node.h | $(GEN)
	$(BOOT_EXTRACT) lib/node.yaml header > $@

$(GEN)/node.c: lib/node.yaml $(BOOT_EXTRACT) src/core/node.c | $(GEN)
	$(BOOT_EXTRACT) lib/node.yaml code > $@

# YAML Parser
$(GEN)/yaml.l: lib/yaml.yaml $(BOOT_EXTRACT) src/yaml/yaml.l | $(GEN)
	$(BOOT_EXTRACT) lib/yaml.yaml lexer > $@

$(GEN)/yaml.y: lib/yaml.yaml $(BOOT_EXTRACT) src/yaml/yaml.y | $(GEN)
	$(BOOT_EXTRACT) lib/yaml.yaml grammar > $@

$(GEN)/lexer_y.c: $(GEN)/yaml.l $(GEN)/parser_y.h $(GEN)/node.h | $(GEN)
	$(LEX) -o $@ $<

$(GEN)/parser_y.c $(GEN)/parser_y.h: $(GEN)/yaml.y $(GEN)/node.h | $(GEN)
	$(YACC) -t -d $< -o $(GEN)/parser_y.c --defines=$(GEN)/parser_y.h

# JSON Parser
$(GEN)/json.l: lib/json.yaml $(BOOT_EXTRACT) src/json/json.l | $(GEN)
	$(BOOT_EXTRACT) lib/json.yaml lexer > $@

$(GEN)/json.y: lib/json.yaml $(BOOT_EXTRACT) src/json/json.y | $(GEN)
	$(BOOT_EXTRACT) lib/json.yaml grammar > $@

$(GEN)/lexer_j.c: $(GEN)/json.l $(GEN)/parser_j.h $(GEN)/node.h | $(GEN)
	$(LEX) -o $@ $<

$(GEN)/parser_j.c $(GEN)/parser_j.h: $(GEN)/json.y $(GEN)/node.h | $(GEN)
	$(YACC) -d $< -o $(GEN)/parser_j.c --defines=$(GEN)/parser_j.h

# LISP Parser
$(GEN)/lisp.l: lib/lisp.yaml $(BOOT_EXTRACT) src/lisp/lisp.l | $(GEN)
	$(BOOT_EXTRACT) lib/lisp.yaml lexer > $@

$(GEN)/lisp.y: lib/lisp.yaml $(BOOT_EXTRACT) src/lisp/lisp.y | $(GEN)
	$(BOOT_EXTRACT) lib/lisp.yaml grammar > $@

$(GEN)/lexer_l.c: $(GEN)/lisp.l $(GEN)/parser_l.h $(GEN)/node.h | $(GEN)
	$(LEX) -o $@ $<

$(GEN)/parser_l.c $(GEN)/parser_l.h: $(GEN)/lisp.y $(GEN)/node.h | $(GEN)
	$(YACC) -d $< -o $(GEN)/parser_l.c --defines=$(GEN)/parser_l.h

# MAKE Parser
$(GEN)/lexer_m.c: src/make/make.l $(GEN)/parser_m.h $(GEN)/node.h | $(GEN)
	$(LEX) -o $@ $<

$(GEN)/parser_m.c $(GEN)/parser_m.h: src/make/make.y $(GEN)/node.h | $(GEN)
	$(YACC) -d $< -o $(GEN)/parser_m.c --defines=$(GEN)/parser_m.h

# Main Binary
SRCS = src/util.c src/core/node.c src/core/main.c \
       src/yaml/y_util.c src/make/m_util.c \
       $(GEN)/lexer_y.c $(GEN)/parser_y.c \
       $(GEN)/lexer_j.c $(GEN)/parser_j.c \
       $(GEN)/lexer_l.c $(GEN)/parser_l.c \
       $(GEN)/lexer_m.c $(GEN)/parser_m.c


$(TITI): $(SRCS) $(GEN)/node.h $(GEN)/node.c
	$(CC) $(CFLAGS) -DPROJECT_NAME=\"$(TITI)\" $(SRCS) -lfl -o $(TITI)

# Circular Test
test-circular: $(TITI)
	./$(TITI) < lib/node.yaml > node.yaml.out
	./$(TITI) < node.yaml.out > node.yaml.out2
	diff node.yaml.out node.yaml.out2
	@echo "Circular test PASSED!"

# YAML Test Suite
tests/yaml-test-suite/data: .gitmodules
	git submodule update --init --recursive tests/yaml-test-suite
	$(MAKE) -C tests/yaml-test-suite data

yaml-test-suite: $(TITI) tests/yaml-test-suite/data
	@./scripts/yaml-test-suite.sh ./$(TITI) tests/yaml-test-suite/data




# Utilities
clean:
	rm -rf $(GEN)
	rm -f $(BOOT_EXTRACT)
	rm -f $(TITI) json lisp jtiti
	rm -f *.out *.out2

deep-clean: clean
	rm -f *.txt
	rm -f repro.yaml test.yaml prompt_test.yaml test_pipe.yaml file.yaml prompt
	rm -rf lib/computer/__pycache__ lib/computer/yaml/__pycache__ lib/computer/x/__pycache__

.PHONY: all clean deep-clean test-circular yaml-test-suite
