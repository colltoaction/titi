include mk/config.mk

# Primary targets
all: stage2

include mk/rules.mk

# Bootstrap
bootstrap: bin/make bin/cc

# UNIX Bootstrapping Stages
# -------------------------
include mk/stage1.mk
include mk/stage2.mk
include mk/targets.mk


# Tests
test: test-circular yaml-test-suite reference-test-suite compare-parsers
	$(MAKE) -C boot/stage0 test-rapidhash-common
	$(MAKE) -C boot/stage0 test-rapidhash-x86_64
	$(MAKE) -C boot/stage0 test-rapidhash-arm64

test-circular yaml-test-suite reference-test-suite compare-parsers:
	$(MAKE) -C tests $@

# Docker
docker-build:
	docker build -t titi .

clean:
	rm -rf $(GEN)
	rm -f $(BOOT_EXTRACT)
	rm -f $(TITI) json lisp jtiti
	rm -f *.out *.out2
	rm -rf boot/stage1/bin boot/stage1/lib boot/stage1/tmp boot/stage1/dev boot/stage1/proc boot/stage1/sys boot/stage1/boot

deep-clean: clean
	rm -f *.txt
	rm -f repro.yaml test.yaml prompt_test.yaml test_pipe.yaml file.yaml prompt
	rm -rf lib/computer/__pycache__ lib/computer/yaml/__pycache__ lib/computer/x/__pycache__
	-docker rmi titi

.PHONY: all clean deep-clean test-circular yaml-test-suite stage1 stage2 build bootstrap bin
