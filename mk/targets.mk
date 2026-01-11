# Target Architectures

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

# ARM64 Target
arm64:
	$(MAKE) -C boot/stage0 arm64

stage2-arm64: stage1
	@echo "--- Stage 2: ARM64 Self-Hosting Rebuild ---"
	$(STAGE1_MAKE) -C . internal-stage2 CC=$(STAGE1_CC) SH=$(STAGE1_SH) TARGET=arm64

# i386 Target
i386:
	$(MAKE) -C boot/stage0 i386

stage2-i386: stage1
	@echo "--- Stage 2: i386 Self-Hosting Rebuild ---"
	$(STAGE1_MAKE) -C . internal-stage2 CC=$(STAGE1_CC) SH=$(STAGE1_SH) TARGET=i386

# x86_64 Target
x86_64:
	$(MAKE) -C boot/stage0 x86_64

stage2-x86_64: stage1
	@echo "--- Stage 2: x86_64 Self-Hosting Rebuild ---"
	$(STAGE1_MAKE) -C . internal-stage2 CC=$(STAGE1_CC) SH=$(STAGE1_SH) TARGET=x86_64

.PHONY: qemu qrun nvidia nboot arm64 stage2-arm64 i386 stage2-i386 x86_64 stage2-x86_64
