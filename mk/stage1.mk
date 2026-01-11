# Stage 1: Bootstrapping Core Tools (make, cc, sh)
# These are built using the host compiler and placed in boot/stage1/bin
# to be used for compiling Stage 2.

# Helper to copy only if different
define copy_if_diff
	@mkdir -p $(dir $(2))
	@if [ ! -e $(2) ] || ! cmp -s $(1) $(2); then \
		cp -v $(1) $(2); \
	fi
endef

boot/stage1/bin/make: build/make
	$(call copy_if_diff,$<,$@)

boot/stage1/bin/cc: build/cc
	$(call copy_if_diff,$<,$@)

boot/stage1/bin/sh: build/sh
	$(call copy_if_diff,$<,$@)

boot/stage1/bin/titi: build/titi
	$(call copy_if_diff,$<,$@)

# Symlink for yaml/parse if needed
boot/stage1/bin/yaml/parse: boot/stage1/bin/titi
	@mkdir -p boot/stage1/bin/yaml
	@ln -sf ../titi $@

stage1-make: boot/stage1/bin/make
stage1-cc:   boot/stage1/bin/cc
stage1-sh:   boot/stage1/bin/sh
stage1-titi: boot/stage1/bin/titi

stage1: stage1-make stage1-cc stage1-sh stage1-titi boot/stage1/bin/yaml/parse

.PHONY: stage1 stage1-make stage1-cc stage1-sh stage1-titi
