#include <stdio.h>
#include <stdlib.h>
#include "parser_c.h"

extern int c_parse();
extern FILE *c_in;

int main(int argc, char **argv) {
    if (argc > 1) {
        FILE *f = fopen(argv[1], "r");
        if (!f) {
            perror(argv[1]);
            return 1;
        }
        c_in = f;
    }
    
    if (c_parse() == 0) {
        printf("Parse successful!\n");
        return 0;
    } else {
        printf("Parse failed.\n");
        return 1;
    }
}
