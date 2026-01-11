%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "node.h"
#include "run_util.h"

// Forward declarations
int r_lex(void);
void r_error(const char *s);

%}

%define api.prefix "r_"
%define api.token.prefix "R_"

%union {
    char *str;
    void *ptr;
}

%token <str> NAME BOOT SUPERCOMPILE RUN TAG LEFT RIGHT OBJ MOR DOM COD CATEGORY MONOID UNIT MULTIPLICATION DIAGRAM
%token <str> STAGE0 STAGE1 STAGE2
%token <str> COLON DASH AMP STAR LBRACE RBRACE LBRACKET RBRACKET COMMA COMPOSITION TENSOR_OP
%token <str> IDENTIFIER STRING
%token ERROR

%type <ptr> morphism atom_morphism supercompilation tensor_morphism path_morphism symmetry_morphism
%type <ptr> anchor alias swap copy merge trace id_morphism stages_map
%type <ptr> stage0_entry stage1_entry stage2_entry object primitive_obj tensor_obj unit_obj

%start bootstrap_sequence

%%

bootstrap_sequence : yaml_stream ;

yaml_stream : header payload ;

header : NAME COLON STRING { printf("Parsing Run Sequence: %s\n", $3); free($3); } ;

payload : BOOT COLON morphism ;

morphism : atom_morphism
         | supercompilation
         | tensor_morphism
         | path_morphism
         | symmetry_morphism
         ;

supercompilation : SUPERCOMPILE morphism { /* supercompile action */ } ;

tensor_morphism : IDENTIFIER COLON morphism { free($1); }
                | tensor_morphism IDENTIFIER COLON morphism { free($2); }
                ;

path_morphism : DASH morphism
              | path_morphism DASH morphism
              ;

symmetry_morphism : anchor | alias | swap | copy | merge | trace ;

anchor : AMP IDENTIFIER morphism { free($2); } ;
alias  : STAR IDENTIFIER { free($2); } ;

swap  : TAG COLON STRING LEFT COLON object RIGHT COLON object { free($3); } ;
copy  : TAG COLON STRING OBJ COLON object { free($3); } ;
merge : TAG COLON STRING OBJ COLON object { free($3); } ;
trace : TAG COLON STRING OBJ COLON object MOR COLON morphism { free($3); } ;

atom_morphism : RUN COLON IDENTIFIER { r_call_run($3); free($3); }
              | IDENTIFIER { r_call_run($1); free($1); }
              | id_morphism
              | stages_map
              ;

id_morphism : TAG COLON STRING DOM COLON object COD COLON object { free($3); } ;

stages_map : stage0_entry | stage1_entry | stage2_entry ;

stage0_entry : STAGE0 COLON morphism ;
stage1_entry : STAGE1 COLON morphism ;
stage2_entry : STAGE2 COLON morphism ;

object : primitive_obj | tensor_obj | unit_obj ;

primitive_obj : STRING { free($1); } ;

tensor_obj : TAG COLON STRING LBRACKET object COMMA object RBRACKET { free($3); } ;

unit_obj : TAG COLON STRING { free($3); }
         | TAG COLON STRING IDENTIFIER { free($3); free($4); } /* For "unit": "I" if I is identifier? bnf says "I" literal but lexer might see identifier */
         ;

%%

void r_error(const char *s) {
    fprintf(stderr, "Run Parser Error: %s\n", s);
}
