#ifndef AUTOMATA_H
#define AUTOMATA_H

#include <stdbool.h>

typedef enum {
    TRANS_CHAR,
    TRANS_EPSILON,
    TRANS_RULE,
    TRANS_ACTION,
    TRANS_CC
} TransType;

typedef struct State State;

typedef struct Transition {
    TransType type;
    int val;
    char *rule_name;
    void (*action)(void *); // Callback for grammar-guided synthesis
    void *action_data;
    State *target;
    struct Transition *next;
} Transition;

struct State {
    int id;
    bool is_final;
    Transition *outs;
    // For NFA graph management
    struct State *next_alloc; 
};

typedef struct {
    State *start;
    State *end;
} Fragment;

// Global NFA context
typedef struct {
    State *states; // Linked list of all states for cleanup
    int state_count;
} AutomataContext;

void fa_init(AutomataContext *ctx);
State* fa_new_state(AutomataContext *ctx);
void fa_add_transition(State *from, State *to, TransType type, char val, char *rule_name);

// Thompson's Construction Primitives
Fragment fa_from_char(AutomataContext *ctx, char c);
Fragment fa_from_rule(AutomataContext *ctx, char *name);
Fragment fa_concat(Fragment first, Fragment second);
Fragment fa_union(AutomataContext *ctx, Fragment first, Fragment second);
Fragment fa_star(AutomataContext *ctx, Fragment frag); // zero or more
Fragment fa_plus(AutomataContext *ctx, Fragment frag); // one or more
Fragment fa_opt(AutomataContext *ctx, Fragment frag);  // zero or one ('?')

#endif
