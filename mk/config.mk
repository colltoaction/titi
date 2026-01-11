# Configuration and Variable Definitions
TITI = build/titi
CC = cc
LEX = flex
YACC := $(shell if [ -x /opt/homebrew/opt/bison/bin/bison ]; then echo /opt/homebrew/opt/bison/bin/bison; else echo bison; fi)
FL_LIBS =
BOOT_EXTRACT = ./boot_extract
GEN = gen
CFLAGS = -g -Wall -Wextra -pedantic -std=c11 -D_POSIX_C_SOURCE=200809L -I. -I./src -I./src/core -I./src/yaml -I./src/json -I./src/lisp -I./src/make -I./src/sh -I./src/bnf -I./src/y -I./src/run -I./$(GEN) -Wno-error=unused-function

# Source Lists
SRCS = src/util.c src/core/main.c src/parser_error.c $(GEN)/node.c \
       src/yaml/yaml_util.c src/json/j_util.c src/lisp/lisp_util.c \
       src/make/m_util.c src/bnf/bnf_util.c src/y/y_util.c \
       $(GEN)/lexer_y.c $(GEN)/parser_y.c \
       $(GEN)/lexer_j.c $(GEN)/parser_j.c \
       $(GEN)/lexer_l.c $(GEN)/parser_l.c \
       $(GEN)/lexer_m.c $(GEN)/parser_m.c \
       $(GEN)/lexer_b.c $(GEN)/parser_b.c \
       $(GEN)/lexer_yy.c $(GEN)/parser_yy.c \
       $(GEN)/lexer_sh.c $(GEN)/parser_sh.c \
       $(GEN)/lexer_r.c $(GEN)/parser_r.c \
       src/sh/sh_util.c src/run/run_util.c
