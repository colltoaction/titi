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

# Stage 1: Bootstrapping Core Tools (make, cc, sh)
stage1-make: bin/make
	$(MAKE) -C boot/stage1 bin/make

stage1-cc: stage1-make
	boot/stage1/bin/make bin/cc
	$(MAKE) -C boot/stage1 bin/cc

stage1-sh: bin/titi-sh
	$(MAKE) -C boot/stage1 copy_sh

stage1: stage1-make stage1-cc stage1-sh

# Stage 2: Self-Hosting
stage2: stage1
	@echo "Creating required directories for chroot..."
	mkdir -p boot/stage1/tmp boot/stage1/dev boot/stage1/proc boot/stage1/sys
	@echo "Copying stage2 sources..."
	mkdir -p boot/stage1/boot/stage2
	cp -r boot/stage2/* boot/stage1/boot/stage2/
	@echo "Running stage2 build in chroot..."
	sudo chroot boot/stage1 /bin/make -C /boot/stage2 CC=/bin/cc

# QEMU Target
qemu:
	$(MAKE) -C boot/stage0 qemu

qrun:
	$(MAKE) -C boot/stage0 qrun

# NVIDIA Target
nvidia:
	$(MAKE) -C boot/stage0 nvidia

nboot:
	$(MAKE) -C boot/stage0 nboot

# Tests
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

.PHONY: all clean deep-clean test-circular yaml-test-suite stage1 stage2 build bootstrap
