#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>

/* PCF Parser API */
extern FILE *pcf_in;
extern int pcf_parse(void);
extern void pcf_print_constraints(void);
extern void pcf_free_constraints(void);

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <pcf_file>\n", argv[0]);
        return 1;
    }
    
    FILE *f = fopen(argv[1], "r");
    if (!f) {
        fprintf(stderr, "Error: Cannot open '%s'\n", argv[1]);
        return 1;
    }
    
    printf("Parsing PCF file: %s\n", argv[1]);
    pcf_in = f;
    
    if (pcf_parse() != 0) {
        fprintf(stderr, "Parse error\n");
        fclose(f);
        return 1;
    }
    
    fclose(f);
    
    printf("\nParsed constraints:\n");
    pcf_print_constraints();
    
    pcf_free_constraints();
    return 0;
}
