%{
/* YAML Parser - LALR-Safe with Cleaned Flow Entries */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "titi.h"

extern int yylineno;
extern char *yytext;
const char* tok_name(int tok);
void yyerror(const char *s);
int yylex(void);
int yyparse(void);
int run_test(const char *input);

/* Node struct and functions moved to titi.h / titi.c */
Node *root = NULL;

int run_test(const char *input) {
    extern int yy_scan_string(const char *);
    yy_scan_string(input);
    if (!yyparse() && root) {
        nyaml(root, 0, 0);
        return 0;
    }
    return 1;
}
%}

%union { char *str; struct Node *node; }
%token DOC_START LBRACKET RBRACKET LBRACE RBRACE COMMA SEQ_ENTRY MAP_KEY COLON NEWLINE INDENT DEDENT NEWLINE_DEDENT NEWLINE_INDENT DOC_END
%token <str> ANCHOR ALIAS TAG PLAIN_SCALAR DQUOTE_STRING SQUOTE_STRING LITERAL_CONTENT LITERAL FOLDED DIRECTIVE

%nonassoc LOW_PREC
%nonassoc TAG ANCHOR
%nonassoc DEDENT NEWLINE_DEDENT NEWLINE_INDENT
%nonassoc NEWLINE
%right COLON

%type <node> stream document node pair atom map_list seq_list seq_entry properties property flow_seq_items flow_map_entries flow_entry flow_seq_item flow_node node_content simple_node
%type <str> plain lines_literal lines_folded block_content special_char block_line anchor_text alias_text tag_text directives

%start stream

%%

stream : /* empty */ { root = nnew(N_STREAM); $$ = root; }
       | stream document { if($2) $1->children = nappend($1->children, $2); $$=$1; }
       | stream DOC_END { $$=$1; }
       | stream NEWLINE { $$=$1; } ;

sep : NEWLINE | NEWLINE_INDENT | NEWLINE_DEDENT | INDENT | DEDENT ;

opt_newlines : /* empty */ | opt_newlines NEWLINE ;

document : opt_newlines node { $$ = ndoc($2, NULL); }
         | opt_newlines DOC_START opt_newlines node { $$ = ndoc($4, strdup("---\n")); }
         | opt_newlines DOC_START opt_newlines { $$ = ndoc(nnull(), strdup("---\n")); }
         | opt_newlines directives DOC_START opt_newlines node { $$ = ndoc($5, $2); }
         | opt_newlines directives DOC_START opt_newlines { $$ = ndoc(nnull(), $2); } ;

directives : DIRECTIVE { char *s = malloc(strlen($1)+6); sprintf(s, "%s\n---\n", $1); free($1); $$ = s; }
           | directives DIRECTIVE { char *s = malloc(strlen($1)+strlen($2)+2); sprintf(s, "%s%s\n", $1, $2); free($1); free($2); $$ = s; }
           | directives NEWLINE { $$ = $1; } ;

node : properties opt_newlines node_content { $$ = napply($3, $1); }
     | properties { $$ = napply(nnull(), $1); }
     | node_content { $$ = $1; } ;

node_content : atom %prec LOW_PREC
     | map_list                          { $$ = nmap($1); }
     | seq_list                          { $$ = nseq($1); }
     | INDENT node DEDENT                { $$ = $2; }
     | LITERAL lines_literal             { $$ = nscalar($2); }
     | FOLDED lines_folded               { $$ = nscalar($2); }
     ;

map_list : pair { $$ = $1; }
         | map_list sep pair { $$ = nappend($1, $3); }
         | map_list pair { $$ = nappend($1, $2); }
         | map_list sep { $$ = $1; } ;

pair : simple_node COLON opt_newlines node { $$ = nappend($1, $4); }
     | simple_node COLON opt_newlines { $$ = nappend($1, nnull()); } %prec LOW_PREC ;

simple_node : properties atom { $$ = napply($2, $1); }
            | properties { $$ = napply(nnull(), $1); }
            | atom { $$ = $1; } ;

atom : flow_node ;

seq_list : seq_entry { $$ = $1; }
         | seq_list sep seq_entry { $$ = nappend($1, $3); }
         | seq_list seq_entry { $$ = nappend($1, $2); }
         | seq_list sep { $$ = $1; } ;

seq_entry : SEQ_ENTRY opt_newlines node { $$ = $3; } | SEQ_ENTRY opt_newlines { $$ = nnull(); } ;

/* removed indented_node */

flow_node : plain { $$ = nscalar($1); } | DQUOTE_STRING { $$ = nscalar($1); } | SQUOTE_STRING { $$ = nscalar($1); }
          | ALIAS { $$ = nalias($1); }
          | LBRACE flow_map_entries RBRACE { $$ = nmap($2); } | LBRACE RBRACE { $$ = nmap(NULL); }
          | LBRACKET flow_seq_items RBRACKET { $$ = nseq($2); } | LBRACKET RBRACKET { $$ = nseq(NULL); }
          ;

plain : PLAIN_SCALAR | plain PLAIN_SCALAR { $$ = jscalar($1, $2); }
      | plain NEWLINE_INDENT plain DEDENT { $$ = jscalar($1, $3); }
      | plain NEWLINE_INDENT plain NEWLINE_DEDENT { $$ = jscalar($1, $3); } ;

lines_literal : block_line { $$ = $1; } 
              | lines_literal NEWLINE block_line { $$ = nlscalar($1, $3); }
              | lines_literal NEWLINE { $$ = nlscalar($1, strdup("")); } ;

lines_folded : block_line { $$ = $1; }
             | lines_folded NEWLINE block_line { $$ = jscalar($1, $3); }
             | lines_folded NEWLINE { $$ = jscalar($1, strdup("")); } ;

block_line : block_content { $$ = $1; }
           | block_line block_content { $$ = jscalar($1, $2); } ;

block_content : plain | special_char | anchor_text | alias_text | tag_text ;

anchor_text : ANCHOR { char *s = malloc(strlen($1)+2); sprintf(s, "&%s", $1); free($1); $$ = s; } ;
alias_text : ALIAS { char *s = malloc(strlen($1)+2); sprintf(s, "*%s", $1); free($1); $$ = s; } ;
tag_text : TAG { char *s = malloc(strlen($1)+2); sprintf(s, "!%s", $1); free($1); $$ = s; } ;

special_char : LBRACE { $$ = strdup("{"); } | RBRACE { $$ = strdup("}"); }
             | LBRACKET { $$ = strdup("["); } | RBRACKET { $$ = strdup("]"); }
             | COLON { $$ = strdup(":"); } | COMMA { $$ = strdup(","); }
             | SEQ_ENTRY { $$ = strdup("-"); } | MAP_KEY { $$ = strdup("?"); } ;

flow_seq_items : flow_seq_item { $$ = $1; } | flow_seq_items COMMA flow_seq_item { $$ = nappend($1, $3); } | flow_seq_items COMMA { $$ = nappend($1, nnull()); } ;
flow_seq_item : node %prec LOW_PREC { $$ = $1; } ;

flow_map_entries : flow_entry { $$ = $1; } | flow_map_entries COMMA flow_entry { $$ = nappend($1, $3); } | flow_map_entries COMMA { $$ = $1; } ;
flow_entry : pair | atom { $$ = nappend($1, nnull()); } %prec LOW_PREC
           | COLON node { $$ = nappend(nnull(), $2); }
           | COLON { $$ = nappend(nnull(), nnull()); } %prec LOW_PREC ;

properties : property | properties property { if($2->anchor) $1->anchor = $2->anchor; if($2->tag) $1->tag = $2->tag; free($2); $$ = $1; } ;
property : ANCHOR { $$ = nnew(0); $$->anchor = $1; } | TAG { $$ = nnew(0); $$->tag = $1; } ;

%%
void yyerror(const char *s) { 
    fprintf(stderr, "--- # error\nline: %d\nerror: \"%s\"\ntoken: \"%s\"\ntext: \"%s\"\n", 
            yylineno, s, tok_name(yychar), yytext); 
}
#include <unistd.h>
int main(int argc, char **argv) {
    if (argc > 1) {
        if (strcmp(argv[1], "--boot") == 0) {
            char *prompt = load_prompt_file("prompt");
            if (!prompt) {
                fprintf(stderr, "Error: Cannot load prompt file\n");
                return 1;
            }
            int result = run_test(prompt);
            free(prompt);
            return result;
        }
        if (strcmp(argv[1], "--idempotent") == 0) {
            char *prompt = load_prompt_file("prompt");
            if (!prompt) {
                fprintf(stderr, "Error: Cannot load prompt file\n");
                return 1;
            }
            int result = run_test(prompt);
            free(prompt);
            return result;
        }
    }
    if (isatty(0)) {
        // Interactive REPL mode
        printf("--- # " PROJECT_NAME " REPL 1.5.2026\n");
        printf("# Categorical YAML Programming Environment\n");
        printf("# Press Ctrl+D to exit, or use Python REPL (./repl.py) for enhanced features\n");
        printf("#\n");
        
        int line_count = 0;
        while (!feof(stdin)) {
            // Show prompt
            if (line_count == 0) {
                printf(">>> "); 
            } else {
                printf("... ");
            }
            fflush(stdout);
            
            // Try to parse
            int parse_result = yyparse();
            
            if (parse_result == 0 && root) {
                // Successful parse - output result
                nyaml(root, 0, 0);
                root = NULL;
                line_count = 0;
            } else {
                // Parse error or incomplete input
                if (feof(stdin)) break;
                
                // Clear to end of line
                int c;
                while ((c = getchar()) != '\n' && c != EOF);
                
                if (c == EOF) break;
                line_count++;
            }
        }
        printf("\n# Goodbye!\n");
        return 0;
    }
    if (!yyparse() && root) { 
        nyaml(root, 0, 0); return 0; 
    } 
    return 1; 
}
