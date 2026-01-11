# Build Rules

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
$(GEN)/yaml.l: lib/yaml.yaml $(BOOT_EXTRACT) grammars/yaml.l | $(GEN)
	$(BOOT_EXTRACT) lib/yaml.yaml lexer > $@

$(GEN)/yaml.y: lib/yaml.yaml $(BOOT_EXTRACT) grammars/yaml.y | $(GEN)
	$(BOOT_EXTRACT) lib/yaml.yaml grammar > $@

$(GEN)/lexer_y.c: $(GEN)/yaml.l $(GEN)/parser_y.h $(GEN)/node.h | $(GEN)
	$(LEX) -o $@ $<

$(GEN)/parser_y.c $(GEN)/parser_y.h: $(GEN)/yaml.y $(GEN)/node.h | $(GEN)
	$(YACC) -t -d $< -o $(GEN)/parser_y.c --defines=$(GEN)/parser_y.h

# JSON Parser
$(GEN)/json.l: lib/json.yaml $(BOOT_EXTRACT) grammars/json.l | $(GEN)
	$(BOOT_EXTRACT) lib/json.yaml lexer > $@

$(GEN)/json.y: lib/json.yaml $(BOOT_EXTRACT) grammars/json.y | $(GEN)
	$(BOOT_EXTRACT) lib/json.yaml grammar > $@

$(GEN)/lexer_j.c: $(GEN)/json.l $(GEN)/parser_j.h $(GEN)/node.h | $(GEN)
	$(LEX) -o $@ $<

$(GEN)/parser_j.c $(GEN)/parser_j.h: $(GEN)/json.y $(GEN)/node.h | $(GEN)
	$(YACC) -d $< -o $(GEN)/parser_j.c --defines=$(GEN)/parser_j.h

# LISP Parser
$(GEN)/lisp.l: lib/lisp.yaml $(BOOT_EXTRACT) grammars/lisp.l | $(GEN)
	$(BOOT_EXTRACT) lib/lisp.yaml lexer > $@

$(GEN)/lisp.y: lib/lisp.yaml $(BOOT_EXTRACT) grammars/lisp.y | $(GEN)
	$(BOOT_EXTRACT) lib/lisp.yaml grammar > $@

$(GEN)/lexer_l.c: $(GEN)/lisp.l $(GEN)/parser_l.h $(GEN)/node.h | $(GEN)
	$(LEX) -o $@ $<

$(GEN)/parser_l.c $(GEN)/parser_l.h: $(GEN)/lisp.y $(GEN)/node.h | $(GEN)
	$(YACC) -d $< -o $(GEN)/parser_l.c --defines=$(GEN)/parser_l.h

# MAKE Parser
$(GEN)/make.l: lib/make.yaml $(BOOT_EXTRACT) grammars/make.l | $(GEN)
	$(BOOT_EXTRACT) lib/make.yaml lexer > $@

$(GEN)/make.y: lib/make.yaml $(BOOT_EXTRACT) grammars/make.y | $(GEN)
	$(BOOT_EXTRACT) lib/make.yaml grammar > $@

$(GEN)/lexer_m.c: $(GEN)/make.l $(GEN)/parser_m.h $(GEN)/node.h | $(GEN)
	$(LEX) -o $@ $<

$(GEN)/parser_m.c $(GEN)/parser_m.h: $(GEN)/make.y $(GEN)/node.h | $(GEN)
	$(YACC) -d $< -o $(GEN)/parser_m.c --defines=$(GEN)/parser_m.h

# C Parser
$(GEN)/c.l: lib/c.yaml $(BOOT_EXTRACT) grammars/c.l | $(GEN)
	$(BOOT_EXTRACT) lib/c.yaml lexer > $@

$(GEN)/c.y: lib/c.yaml $(BOOT_EXTRACT) grammars/c.y | $(GEN)
	$(BOOT_EXTRACT) lib/c.yaml grammar > $@

$(GEN)/lexer_c.c: $(GEN)/c.l $(GEN)/parser_c.h $(GEN)/node.h | $(GEN)
	$(LEX) -o $@ $<

$(GEN)/parser_c.c $(GEN)/parser_c.h: $(GEN)/c.y $(GEN)/node.h | $(GEN)
	$(YACC) -d $< -o $(GEN)/parser_c.c --defines=$(GEN)/parser_c.h

# BNF Parser
$(GEN)/bnf.l: lib/bnf.yaml $(BOOT_EXTRACT) grammars/bnf.l | $(GEN)
	$(BOOT_EXTRACT) lib/bnf.yaml lexer > $@

$(GEN)/bnf.y: lib/bnf.yaml $(BOOT_EXTRACT) grammars/bnf.y | $(GEN)
	$(BOOT_EXTRACT) lib/bnf.yaml grammar > $@

$(GEN)/lexer_b.c: $(GEN)/bnf.l $(GEN)/parser_b.h $(GEN)/node.h | $(GEN)
	$(LEX) -o $@ $<

$(GEN)/parser_b.c $(GEN)/parser_b.h: $(GEN)/bnf.y $(GEN)/node.h | $(GEN)
	$(YACC) -d $< -o $(GEN)/parser_b.c --defines=$(GEN)/parser_b.h

# Y Parser (.y files)
$(GEN)/y.l: lib/y.yaml $(BOOT_EXTRACT) grammars/y.l | $(GEN)
	$(BOOT_EXTRACT) lib/y.yaml lexer > $@

$(GEN)/y.y: lib/y.yaml $(BOOT_EXTRACT) grammars/y.y | $(GEN)
	$(BOOT_EXTRACT) lib/y.yaml grammar > $@

$(GEN)/lexer_yy.c: $(GEN)/y.l $(GEN)/parser_yy.h $(GEN)/node.h | $(GEN)
	$(LEX) -P yy -o $@ $<

$(GEN)/parser_yy.c $(GEN)/parser_yy.h: $(GEN)/y.y $(GEN)/node.h | $(GEN)
	$(YACC) -p yy -d $< -o $(GEN)/parser_yy.c --defines=$(GEN)/parser_yy.h

# SH Parser
$(GEN)/sh.l: lib/sh.yaml $(BOOT_EXTRACT) grammars/sh.l | $(GEN)
	$(BOOT_EXTRACT) lib/sh.yaml lexer > $@

$(GEN)/sh.y: lib/sh.yaml $(BOOT_EXTRACT) grammars/sh.y | $(GEN)
	$(BOOT_EXTRACT) lib/sh.yaml grammar > $@

$(GEN)/lexer_sh.c: $(GEN)/sh.l $(GEN)/parser_sh.h $(GEN)/node.h | $(GEN)
	$(LEX) -o $@ $<

$(GEN)/parser_sh.c $(GEN)/parser_sh.h: $(GEN)/sh.y $(GEN)/node.h | $(GEN)
	$(YACC) -d $< -o $(GEN)/parser_sh.c --defines=$(GEN)/parser_sh.h

# Run Parser (r)
$(GEN)/run.l: lib/run.yaml $(BOOT_EXTRACT) grammars/run.l | $(GEN)
	$(BOOT_EXTRACT) lib/run.yaml lexer > $@

$(GEN)/run.y: lib/run.yaml $(BOOT_EXTRACT) grammars/run.y | $(GEN)
	$(BOOT_EXTRACT) lib/run.yaml grammar > $@

$(GEN)/lexer_r.c: $(GEN)/run.l $(GEN)/parser_r.h $(GEN)/node.h | $(GEN)
	$(LEX) -o $@ $<

$(GEN)/parser_r.c $(GEN)/parser_r.h: $(GEN)/run.y $(GEN)/node.h | $(GEN)
	$(YACC) -d $< -o $(GEN)/parser_r.c --defines=$(GEN)/parser_r.h

# Main Binary
$(TITI): $(SRCS) $(GEN)/node.h $(GEN)/node.c
	@mkdir -p $(dir $(TITI))
	$(CC) $(CFLAGS) -DPROJECT_NAME=\"$(TITI)\" $(SRCS) $(FL_LIBS) -o $(TITI)

# Bootstrap (Stage 1/2 shared)
build/make: src/make/make_main.c src/util.c $(GEN)/node.c src/make/m_util.c $(GEN)/lexer_m.c $(GEN)/parser_m.c
	@mkdir -p build
	$(CC) $(CFLAGS) $^ $(FL_LIBS) -o $@

build/cc: src/c/c_main.c src/util.c $(GEN)/node.c $(GEN)/lexer_c.c $(GEN)/parser_c.c
	@mkdir -p build
	$(CC) $(CFLAGS) $^ $(FL_LIBS) -o $@

build/sh: src/sh/sh_main.c src/sh/sh_util.c src/sh/sh_readline.c src/util.c $(GEN)/node.c $(GEN)/lexer_sh.c $(GEN)/parser_sh.c
	@mkdir -p build
	$(CC) $(CFLAGS) $^ $(FL_LIBS) -o $@
