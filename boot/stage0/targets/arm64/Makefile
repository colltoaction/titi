# ARM64 Target Makefile
UNAME_S := $(shell uname -s)
UNAME_M := $(shell uname -m)

# Defaults (Linux / Cross)
CC = aarch64-linux-gnu-gcc
QEMU = qemu-aarch64-static
CFLAGS_STATIC = -static

ifeq ($(UNAME_S),Darwin)
	ifeq ($(UNAME_M),arm64)
		CC = cc
		QEMU =
		CFLAGS_STATIC =
	endif
endif

CFLAGS = -Wall -Wextra -pedantic -std=c11 $(CFLAGS_STATIC) -I../../common/rapidhash

BINS = titi_arm64 rapidhash_arm64
RAPID_SC = rapidhash_spec_8.c rapidhash_spec_16.c rapidhash_spec_24.c rapidhash_spec_32.c rapidhash_spec_48.c rapidhash_spec_64.c rapidhash_spec_128.c

.PHONY: all clean run

all: $(BINS)

titi_arm64: titi_arm64.c
	$(CC) $(CFLAGS) -o $@ $<

rapidhash_arm64: rapidhash_demo_arm64.c $(RAPID_SC)
	$(CC) $(CFLAGS) -o $@ $^

run: $(BINS)
	@echo "--- Running titi_arm64 on QEMU ---"
	$(QEMU) ./titi_arm64
	@echo "\n--- Running rapidhash_arm64 on QEMU ---"
	$(QEMU) ./rapidhash_arm64 "$(ARGS)"

clean:
	rm -f $(BINS)
