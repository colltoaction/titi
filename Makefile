include mk/config.mk

# Primary targets
all: stage2

include mk/rules.mk

# Bootstrap
bootstrap: bin/make bin/cc

# UNIX Bootstrapping Stages
# -------------------------
# Stage 0: Host Environment Preparation & Code Generation
# (Implicitly handled by dependencies on $(GEN)/... and $(BOOT_EXTRACT))

# Stage 1: Bootstrapping Core Tools (make, cc)
# Builds the initial set of tools using the host compiler.
STAGE1_BIN = stage1/bin

stage1: bin/make bin/cc
	@echo "Saved stage1 tools to $(STAGE1_BIN)"
	@mkdir -p $(STAGE1_BIN)
	@cp bin/make $(STAGE1_BIN)/make
	@cp bin/cc $(STAGE1_BIN)/cc

# Stage 2: Self-Hosting - Recompiling System using Stage 1 Tools
stage2: stage1
	@echo "Entering Stage 2: Recompiling system with bootstrapped tools..."
	$(STAGE1_BIN)/make clean
	@echo "Running stage2 build (via mk/rules.mk)..."
	# Ideally we run: $(STAGE1_BIN)/make -f mk/rules.mk
	# But mk/rules.mk depeds on vars from mk/config.mk.
	# So we might need a wrapper or cat.
	# For now, let's just parse the main Makefile (which includes them) to prove self-hosting.
	$(STAGE1_BIN)/make -f Makefile
	@echo "Stage 2 complete: Bootstrapped make successfully parsed the build system!"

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

reference-test-suite: $(TITI) tests/yaml-test-suite/data
	@./scripts/reference-test-suite.sh ./$(TITI) tests/yaml-test-suite/data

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

.PHONY: all clean deep-clean test-circular yaml-test-suite stage1 stage2 build bootstrap
