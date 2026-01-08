#include "mini_libc.h"

// Simple bump allocator with header
#ifdef ICE40
static uint8_t heap[2 * 1024]; // 2KB heap for FPGA
#else
static uint8_t heap[64 * 1024]; // 64KB heap
#endif
static size_t heap_ptr = 0;

typedef struct {
    size_t size;
} AllocHeader;

void *malloc(size_t size) {
    // 8-byte alignment
    size = (size + 7) & ~7;
    size += sizeof(AllocHeader);
    
    if (heap_ptr + size > sizeof(heap)) return NULL;
    
    AllocHeader *h = (AllocHeader*)&heap[heap_ptr];
    h->size = size - sizeof(AllocHeader);
    heap_ptr += size;
    return (void*)(h + 1);
}

void free(void *ptr) {
    (void)ptr; // No-op
}

void *calloc(size_t nmemb, size_t size) {
    size_t total = nmemb * size;
    void *ptr = malloc(total);
    if (ptr) memset(ptr, 0, total);
    return ptr;
}

void *realloc(void *ptr, size_t size) {
    if (!ptr) return malloc(size);
    
    AllocHeader *h = ((AllocHeader*)ptr) - 1;
    size_t old_size = h->size;
    
    void *new_ptr = malloc(size);
    if (!new_ptr) return NULL;
    
    size_t copy_size = old_size < size ? old_size : size;
    memcpy(new_ptr, ptr, copy_size);
    return new_ptr;
}

size_t strlen(const char *s) {
    const char *p = s;
    while (*p) p++;
    return p - s;
}

char *strcpy(char *dest, const char *src) {
    char *d = dest;
    while ((*d++ = *src++));
    return dest;
}

char *strcat(char *dest, const char *src) {
    char *d = dest;
    while (*d) d++;
    while ((*d++ = *src++));
    return dest;
}

int strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(const unsigned char*)s1 - *(const unsigned char*)s2;
}

char *strdup(const char *s) {
    size_t len = strlen(s) + 1;
    char *d = malloc(len);
    if (d) memcpy(d, s, len);
    return d;
}

void *memset(void *s, int c, size_t n) {
    uint8_t *p = s;
    while (n--) *p++ = c;
    return s;
}

void *memcpy(void *dest, const void *src, size_t n) {
    uint8_t *d = dest;
    const uint8_t *s = src;
    while (n--) *d++ = *s++;
    return dest;
}

char *strchr(const char *s, int c) {
    while (*s != (char)c) {
        if (!*s++) return NULL;
    }
    return (char *)s;
}

char *strpbrk(const char *s, const char *accept) {
    while (*s) {
        if (strchr(accept, *s)) return (char *)s;
        s++;
    }
    return NULL;
}

char *strstr(const char *haystack, const char *needle) {
    if (!*needle) return (char *)haystack;
    for (; *haystack; haystack++) {
        if (*haystack == *needle) {
            const char *h = haystack, *n = needle;
            while (*h && *n && *h == *n) {
                h++; n++;
            }
            if (!*n) return (char *)haystack;
        }
    }
    return NULL;
}

// IO Stubs
static void print_dec(int n) {
    if (n < 0) {
        kputc('-');
        n = -n;
    }
    if (n / 10) print_dec(n / 10);
    kputc((n % 10) + '0');
}

static void print_s(const char *s) {
    while (*s) kputc(*s++);
}

static void print_hex(unsigned int n) {
    const char *digits = "0123456789abcdef";
    for (int i = 28; i >= 0; i -= 4) {
        kputc(digits[(n >> i) & 0xF]);
    }
}

int printf(const char *format, ...) {
    va_list ap;
    va_start(ap, format);
    while (*format) {
        if (*format == '%') {
            format++;
            switch (*format) {
                case 's': print_s(va_arg(ap, char*)); break;
                case 'd': print_dec(va_arg(ap, int)); break;
                case 'x': print_hex(va_arg(ap, unsigned int)); break;
                case 'c': kputc((char)va_arg(ap, int)); break;
                default: kputc('%'); kputc(*format); break;
            }
        } else {
            kputc(*format);
        }
        format++;
    }
    va_end(ap);
    return 0;
}

int sprintf(char *str, const char *format, ...) {
    va_list ap;
    va_start(ap, format);
    char *out = str;
    while (*format) {
        if (*format == '%') {
            format++;
            if (*format == 's') {
                char *s = va_arg(ap, char*);
                while (*s) *out++ = *s++;
            } else if (*format == 'd') {
                 // skip int formatting for now
                 va_arg(ap, int);
            }
        } else {
            *out++ = *format;
        }
        format++;
    }
    *out = 0;
    va_end(ap);
    return out - str;
}

int putchar(int c) {
    kputc(c);
    return c;
}
