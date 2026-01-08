#ifndef MINI_LIBC_H
#define MINI_LIBC_H

#include <stddef.h>
#include <stdarg.h>
#include <stdint.h>

// External hook for output
void kputc(char c);

// Memory
void *malloc(size_t size);
void free(void *ptr);
void *calloc(size_t nmemb, size_t size);
void *realloc(void *ptr, size_t size);

// String
size_t strlen(const char *s);
char *strcpy(char *dest, const char *src);
char *strcat(char *dest, const char *src);
int strcmp(const char *s1, const char *s2);
char *strdup(const char *s);
void *memset(void *s, int c, size_t n);
void *memcpy(void *dest, const void *src, size_t n);
char *strchr(const char *s, int c);
char *strpbrk(const char *s, const char *accept);
char *strstr(const char *haystack, const char *needle);

// IO
int printf(const char *format, ...);
int sprintf(char *str, const char *format, ...);
int putchar(int c);

#endif
