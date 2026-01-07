#include <stdio.h>
extern int yyparse(void);
extern int yydebug;
int main() {
    yydebug = 1;
    return yyparse();
}
