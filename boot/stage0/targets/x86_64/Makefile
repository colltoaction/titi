# x86_64 Target Makefile
CC = cc
CFLAGS = -Wall -Wextra -pedantic -std=c11 -m64 -I../../common/rapidhash

BINS = titi_x86_64 rapidhash_x86_64
RAPID_SC = rapidhash_spec_8.c rapidhash_spec_16.c rapidhash_spec_32.c rapidhash_spec_64.c rapidhash_spec_128.c

.PHONY: all clean

all: $(BINS)

titi_x86_64: titi_x86_64.c
	$(CC) $(CFLAGS) -o $@ $<

rapidhash_x86_64: rapidhash_demo_x86_64.c $(RAPID_SC)
	$(CC) $(CFLAGS) -o $@ $^


UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
	QEMU_CMD =
else
	QEMU_CMD = qemu-x86_64
endif

run: $(BINS)
	@echo "--- Running titi_x86_64 ---"
	$(QEMU_CMD) ./titi_x86_64
	@echo "\n--- Running rapidhash_x86_64 ---"
	$(QEMU_CMD) ./rapidhash_x86_64 "$(ARGS)"

clean:
	rm -f $(BINS)
