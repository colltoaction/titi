ROOT := ..
include $(ROOT)/mk/config.mk

# Circular Test
test-circular: $(ROOT)/$(TITI)
	$(ROOT)/$(TITI) < $(ROOT)/lib/node.yaml > node.yaml.out
	$(ROOT)/$(TITI) < node.yaml.out > node.yaml.out2
	diff node.yaml.out node.yaml.out2
	@echo "Circular test PASSED!"
	@rm -f node.yaml.out node.yaml.out2

# YAML Test Suite
yaml-test-suite/data: $(ROOT)/.gitmodules
	git -C $(ROOT) submodule update --init --recursive tests/yaml-test-suite
	$(MAKE) -C yaml-test-suite data

yaml-test-suite: $(ROOT)/$(TITI) yaml-test-suite/data
	@$(ROOT)/scripts/yaml-test-suite.sh $(ROOT)/$(TITI) yaml-test-suite/data

reference-test-suite: $(ROOT)/$(TITI) yaml-test-suite/data
	@$(ROOT)/scripts/reference-test-suite.sh $(ROOT)/$(TITI) yaml-test-suite/data

# Compare metacircular parsers
compare-parsers:
	@./compare-parsers.sh

.PHONY: test-circular yaml-test-suite reference-test-suite compare-parsers
