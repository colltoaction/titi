all: build test

build:
	cc -o titi main.c node.c

test:
	./titi --boot
