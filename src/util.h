#ifndef UTIL_H
#define UTIL_H

#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "node.h"

// Common string processing
char* u_dup(const char* s);
char* u_ndup(const char* s, size_t n);
char* u_unquote(const char* s, size_t n);
char* u_trim(const char* s, size_t n, int left, int right);

// File loading
char* u_load_file(const char* filename);

// Common lexer helpers
int u_token_char(int t);

#endif
