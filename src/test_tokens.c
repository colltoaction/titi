#include <stdio.h>
#include "parser.h"
extern int yylex(void);
extern char *yytext;
extern int yylineno;
extern FILE *yyin;
const char* tok_name(int tok);
YYSTYPE yylval;

int main() {
    int tok;
    while ((tok = yylex()) != 0) {
        printf("Line %d: %s = '%s'\n", yylineno, tok_name(tok), yytext);
    }
    printf("Line %d: EOF\n", yylineno);
    return 0;
}
