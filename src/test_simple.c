#include <stdio.h>
#include "parser.h"
extern int yyparse();
extern void *root;
int main() {
    int result = yyparse();
    printf("Parse result: %d\n", result);
    return result;
}
