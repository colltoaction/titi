#include <stdio.h>
#include <string.h>

extern int y_parse();
extern int yydebug;
extern void *root;

int main() {
    yydebug = 1;  // Enable parser debugging
    
    // Test input: "- a\n- b\n"
    FILE *f = fopen("/tmp/test.yaml", "w");
    fprintf(f, "- a\n- b\n");
    fclose(f);
    
    freopen("/tmp/test.yaml", "r", stdin);
    
    int result = y_parse();
    printf("Parse result: %d\n", result);
    
    return result;
}
