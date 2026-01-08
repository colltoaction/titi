%{
/* PCF Parser - Physical Constraints File for iCE40 FPGAs */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int pcf_line;
extern int pcf_lex(void);
void pcf_error(const char *s);

/* Constraint list - global for simplicity */
typedef struct pcf_constraint {
    char *signal;
    char *pin;
    int warn_no_port;
    struct pcf_constraint *next;
} pcf_constraint_t;

pcf_constraint_t *pcf_constraints = NULL;

void pcf_add_constraint(const char *signal, const char *pin, int warn_no_port);
%}

%union {
    int num;
    char *str;
}

%token SET_IO WARN_NO_PORT NOWARN
%token LBRACKET RBRACKET NEWLINE
%token <str> IDENTIFIER ALPHA_PIN
%token <num> NUMBER

%type <str> signal_name pin_number
%type <num> options

%define api.prefix {pcf_}

%%

source_text:
    /* empty */
    | source_text line
    ;

line:
    constraint
    | NEWLINE
    ;

constraint:
    SET_IO options signal_name pin_number {
        pcf_add_constraint($3, $4, $2);
        free($3);
        free($4);
    }
    | SET_IO options signal_name pin_number NEWLINE {
        pcf_add_constraint($3, $4, $2);
        free($3);
        free($4);
    }
    ;

options:
    /* empty */ { $$ = 0; }
    | WARN_NO_PORT { $$ = 1; }
    | NOWARN { $$ = 0; }
    ;

signal_name:
    IDENTIFIER { $$ = $1; }
    | IDENTIFIER LBRACKET NUMBER RBRACKET {
        char buf[256];
        snprintf(buf, sizeof(buf), "%s[%d]", $1, $3);
        $$ = strdup(buf);
        free($1);
    }
    ;

pin_number:
    NUMBER {
        char buf[32];
        snprintf(buf, sizeof(buf), "%d", $1);
        $$ = strdup(buf);
    }
    | ALPHA_PIN { $$ = $1; }
    ;

%%

void pcf_error(const char *s) {
    fprintf(stderr, "PCF parse error at line %d: %s\n", pcf_line, s);
}

void pcf_add_constraint(const char *signal, const char *pin, int warn_no_port) {
    pcf_constraint_t *c = malloc(sizeof(pcf_constraint_t));
    c->signal = strdup(signal);
    c->pin = strdup(pin);
    c->warn_no_port = warn_no_port;
    c->next = pcf_constraints;
    pcf_constraints = c;
}

/* API for querying constraints */
const char *pcf_lookup_pin(const char *signal) {
    for (pcf_constraint_t *c = pcf_constraints; c; c = c->next) {
        if (strcmp(c->signal, signal) == 0) {
            return c->pin;
        }
    }
    return NULL;
}

void pcf_free_constraints(void) {
    while (pcf_constraints) {
        pcf_constraint_t *next = pcf_constraints->next;
        free(pcf_constraints->signal);
        free(pcf_constraints->pin);
        free(pcf_constraints);
        pcf_constraints = next;
    }
}

void pcf_print_constraints(void) {
    printf("PCF Constraints:\n");
    for (pcf_constraint_t *c = pcf_constraints; c; c = c->next) {
        printf("  %s -> %s%s\n", c->signal, c->pin, 
               c->warn_no_port ? " (warn-no-port)" : "");
    }
}
