# i386 Target Makefile
CC = cc
CFLAGS = -Wall -Wextra -pedantic -std=c11 -m32 -I../../targets/nvidia/rapidhash

BINS = titi_i386 rapidhash_i386
RAPID_SC = rapidhash_spec_8.c rapidhash_spec_16.c rapidhash_spec_32.c rapidhash_spec_64.c rapidhash_spec_128.c

.PHONY: all clean

all: $(BINS)

titi_i386: titi_i386.c
	$(CC) $(CFLAGS) -o $@ $< || (echo "Skipping i386 build: -m32 not supported" && touch $@)

rapidhash_i386: rapidhash_demo_i386.c $(RAPID_SC)
	$(CC) $(CFLAGS) -o $@ $^ || (echo "Skipping i386 rapidhash: -m32 not supported" && touch $@)

clean:
	rm -f $(BINS)
