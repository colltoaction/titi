CC = cc
CFLAGS = -Wall -Wextra -pedantic -std=c11 -I. -I..

# Files
GEN_SRC = supercompiler/c_gen.c
GEN_BIN = supercompiler/c_gen
VALIDATOR_SRC = tests/validator.c
VALIDATOR_BIN = tests/validator
HEADER = tests/specialized_hashes.h

.PHONY: all clean run

all: $(VALIDATOR_BIN)

$(GEN_BIN): $(GEN_SRC)
	$(CC) $(CFLAGS) -o $@ $<

$(HEADER): $(GEN_BIN)
	./$(GEN_BIN) 4 >> $@
	./$(GEN_BIN) 37 >> $@
	./$(GEN_BIN) 93 >> $@

$(VALIDATOR_BIN): $(VALIDATOR_SRC) $(HEADER)
	$(CC) $(CFLAGS) -o $@ $(VALIDATOR_SRC)

run: $(VALIDATOR_BIN)
	./$(VALIDATOR_BIN)

clean:
	rm -f $(GEN_BIN) $(VALIDATOR_BIN) $(HEADER)
