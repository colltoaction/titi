# Stage 2: Self-Hosting
# Always use tools from Stage 1: CC, MAKE, and SH
STAGE1_MAKE = boot/stage1/bin/make
STAGE1_CC   = boot/stage1/bin/cc
STAGE1_SH   = boot/stage1/bin/sh

stage2: stage1
	@echo "--- Stage 2: Self-Hosting Rebuild ---"
	@echo "Using Stage 1 Tools:"
	@echo "  CC:   $(STAGE1_CC)"
	@echo "  MAKE: $(STAGE1_MAKE)"
	@echo "  SH:   $(STAGE1_SH)"
	@mkdir -p boot/stage1/tmp boot/stage1/dev boot/stage1/proc boot/stage1/sys
	@mkdir -p boot/stage1/boot/stage2
	@cp -r boot/stage2/* boot/stage1/boot/stage2/ 2>/dev/null || true
	@if [ -f "$(STAGE1_MAKE)" ]; then \
		echo "Running stage2 build with bootstrapped tools..."; \
		$(STAGE1_MAKE) -C . internal-stage2 CC=$(STAGE1_CC) SH=$(STAGE1_SH); \
	else \
		echo "Error: Stage 1 tools not found. Cannot proceed to Stage 2."; \
		exit 1; \
	fi

internal-stage2:
	@echo "Executing internal-stage2 build for $(TARGET)..."
	@echo "  SHELL: $(SH)"
	@echo "  CC:    $(CC)"
	@if [ "$$USE_CHROOT" = "1" ]; then \
		sudo chroot boot/stage1 /bin/make -C /boot/stage2 CC=/bin/cc TARGET=$(TARGET); \
	else \
		$(MAKE) -C src CC=$(CC) SHELL=$(SH) TARGET=$(TARGET); \
		$(MAKE) build/make build/cc build/sh CC=$(CC) SHELL=$(SH); \
	fi

bin: stage2
	@echo "--- Organizing Stage 2 Binaries into bin/titi/ ---"
	@mkdir -p bin/titi
	@cp -v build/titi bin/titi/titi
	@cp -v build/make bin/titi/make
	@cp -v build/cc bin/titi/cc
	@cp -v build/sh bin/titi/sh
	@echo "✅ Binaries for $(shell uname -m) ready in bin/titi/"
	@ls -F bin/titi/

.PHONY: stage2 internal-stage2 bin
