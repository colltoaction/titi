#include <stdio.h>

// Parser error handlers
void y_error(const char *s) { 
    fprintf(stderr, "YAML Error: %s\n", s); 
}

void j_error(const char *s) { 
    fprintf(stderr, "JSON Error: %s\n", s); 
}

void l_error(const char *s) { 
    fprintf(stderr, "LISP Error: %s\n", s); 
}

void m_error(const char *s) { 
    fprintf(stderr, "MAKE Error: %s\n", s); 
}

void b_error(const char *s) { 
    fprintf(stderr, "BNF Error: %s\n", s); 
}

void sh_error(const char *s) { 
    fprintf(stderr, "SHELL Error: %s\n", s); 
}
