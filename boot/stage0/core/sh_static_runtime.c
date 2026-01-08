#include "mini_libc.h"
#include <stdbool.h>
// Include the generated tables (expecting via -I path or local)
#include "sh_static.h"

// Re-definitions consistent with automata.h
// Enum constants provided by automata.h via sh_static.h
// enum { TRANS_CHAR, ... };

char captured_cmd[64]; // Reduced size

// Helper functions (same as in sh_grammar.c but we need them here)
int isspace(int c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}
int isupper(int c) {
    return (c >= 'A' && c <= 'Z');
}

void skip_ws(char **p) {
    while (isspace(**p)) (*p)++;
}

void act_exec_cmd() {
    printf("Shell Exec: %s\n", captured_cmd);
    if (strcmp(captured_cmd, "cd") == 0) {
        printf("CD (mock)\n");
    } else if (strcmp(captured_cmd, "exit") == 0) {
        printf("EXIT\n");
    } else if (strcmp(captured_cmd, "ls") == 0) {
        printf("LS (mock)\n");
    } else {
        printf("CMD? %s\n", captured_cmd);
    }
    captured_cmd[0] = 0;
}

void call_action(const char *name) {
    if (strcmp(name, "exec_cmd") == 0) {
        act_exec_cmd();
    }
}

// Continuation for recursion
typedef struct Continuation {
    int start_id;
    int end_id;
    struct Continuation *prev;
} Continuation;

bool static_match(int state_id, int end_state_id, Continuation *cont, char **input, bool skip_spaces) {
    if (skip_spaces) skip_ws(input);
    char *orig_p = *input;
    
    if (state_id == end_state_id) {
        if (!cont) return true;
        return static_match(cont->start_id, cont->end_id, cont->prev, input, skip_spaces);
    }

    // Get State Info
    // static_states is indexed by ID, but let's verify
    // Our generator outputs them in order 0..N, so direct access is safe.
    StaticState st = static_states[state_id];
    
    // Iterate Transitions
    for (int i = 0; i < st.trans_count; i++) {
        StaticTransition t = static_transitions[st.trans_offset + i];
        char *p = orig_p;
        
        if (t.type == TRANS_CHAR) {
            if (*p == (char)t.val) {
                char *rule_p = p + 1;
                if (static_match(t.target_id, end_state_id, cont, &rule_p, skip_spaces)) {
                    *input = rule_p;
                    return true;
                }
            }
        } else if (t.type == TRANS_EPSILON) {
            if (static_match(t.target_id, end_state_id, cont, &p, skip_spaces)) {
                *input = p;
                return true;
            }
        } else if (t.type == TRANS_ACTION) {
            call_action(t.rule_name);
            if (static_match(t.target_id, end_state_id, cont, &p, skip_spaces)) {
                 *input = p;
                 return true;
            }
        } else if (t.type == TRANS_RULE) {
             // Find rule
             int rule_idx = -1;
             for (int r=0; r<static_rule_count; r++) {
                 if (strcmp(static_rules[r].name, t.rule_name) == 0) {
                     rule_idx = r;
                     break;
                 }
             }
             
             if (rule_idx != -1) {
                 char *rule_p = p;
                 bool is_token = isupper(static_rules[rule_idx].name[0]);
                 
                 if (is_token) {
                     while(isspace(*rule_p)) rule_p++; // skip leading ws for tokens
                     char *start_p = rule_p;
                     
                     if (static_match(static_rules[rule_idx].start_state_id,
                                    static_rules[rule_idx].end_state_id,
                                    NULL, &rule_p, false)) { // inner match no skip ws inside token
                         
                         // Capture IDENTIFIER
                         int len = rule_p - start_p;
                         if (strcmp(static_rules[rule_idx].name, "IDENTIFIER") == 0) {
                             if (captured_cmd[0] == 0) {
                                 if (len >= 63) len = 63;
                                 memcpy(captured_cmd, start_p, len);
                                 captured_cmd[len] = 0;
                             }
                         }
                         
                         if (static_match(t.target_id, end_state_id, cont, &rule_p, true)) {
                             *input = rule_p;
                             return true;
                         }
                     }
                 } else {
                     // Recurse rule
                     Continuation next_cont = { t.target_id, end_state_id, cont };
                     if (static_match(static_rules[rule_idx].start_state_id,
                                    static_rules[rule_idx].end_state_id,
                                    &next_cont, &rule_p, true)) {
                         *input = rule_p;
                         return true;
                     }
                 }
             }
        }
    }
    
    return false;
}

void sh_grammar_init() {
    printf("Static Shell Initialized (%d rules, %d states)\n", static_rule_count, static_state_count);
}

void sh_run_command(char *cmd) {
    char *p = cmd;
    captured_cmd[0] = 0;
    
    // Find sh_program
    int rule_idx = -1;
    for(int i=0; i<static_rule_count; i++) {
        if (strcmp(static_rules[i].name, "sh_program") == 0) {
            rule_idx = i;
            break;
        }
    }
    
    if (rule_idx != -1) {
        if (static_match(static_rules[rule_idx].start_state_id, 
                         static_rules[rule_idx].end_state_id, 
                         NULL, &p, true)) {
             // Success
        } else {
             printf("Syntax Error\n");
        }
    }
}
