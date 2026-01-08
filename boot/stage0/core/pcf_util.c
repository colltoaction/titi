/* PCF Utility Implementation - Physical Constraints File Parser */
#include "pcf_util.h"
#include <stdio.h>
#include <stdlib.h>

/* Forward declarations from generated parser */
extern FILE *pcf_in;
extern int pcf_parse(void);
extern void pcf_restart(FILE *input_file);
extern void pcf_free_constraints(void);
extern void pcf_print_constraints(void);
extern const char *pcf_lookup_pin(const char *signal);

int pcf_parse_file(const char *filename) {
    fprintf(stderr, "DEBUG: pcf_parse_file called with: %s\n", filename);
    
    FILE *f = fopen(filename, "r");
    if (!f) {
        fprintf(stderr, "Error: Cannot open PCF file '%s'\n", filename);
        return -1;
    }
    
    fprintf(stderr, "DEBUG: File opened successfully, initializing parser...\n");
    pcf_in = f;
    pcf_restart(f);
    
    fprintf(stderr, "DEBUG: Calling pcf_parse()...\n");
    int result = pcf_parse();
    fprintf(stderr, "DEBUG: pcf_parse() returned: %d\n", result);
    
    fclose(f);
    
    if (result != 0) {
        fprintf(stderr, "Error: Failed to parse PCF file '%s'\n", filename);
        return -1;
    }
    
    return 0;
}
