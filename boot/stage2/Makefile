STAGE1_BIN = ../stage1/bin

all:
	@echo "Entering Stage 2: Recompiling system with bootstrapped tools..."
	$(STAGE1_BIN)/make -C ../.. clean
	@echo "Running stage2 build..."
	$(STAGE1_BIN)/make -C ../.. -f Makefile CC=$(CC)
	@echo "Stage 2 complete: Bootstrapped make successfully parsed the build system!"
