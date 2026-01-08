#define _POSIX_C_SOURCE 200809L
#include <stdlib.h>
#ifdef BARE_METAL
#include "mini_libc.h"
#else
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif
#include "automata.h"

void fa_init(AutomataContext *ctx) {
    ctx->states = NULL;
    ctx->state_count = 0;
}

State* fa_new_state(AutomataContext *ctx) {
    State *s = calloc(1, sizeof(State));
    s->id = ctx->state_count++;
    s->is_final = false;
    s->outs = NULL;
    
    // Add to pool
    s->next_alloc = ctx->states;
    ctx->states = s;
    return s;
}

void fa_add_transition(State *from, State *to, TransType type, char val, char *rule_name) {
    Transition *t = calloc(1, sizeof(Transition));
    t->type = type;
    t->val = val;
    t->rule_name = NULL;
    t->action = NULL;
    t->action_data = NULL;
    if (rule_name) t->rule_name = strdup(rule_name);
    t->target = to;
    
    // printf("FA: %d --(%d)--> %d [%s]\n", from->id, type, to->id, rule_name ? rule_name : "");
    // Append to list
    if (!from->outs) {
        from->outs = t;
    } else {
        Transition *cur = from->outs;
        while (cur->next) cur = cur->next;
        cur->next = t;
    }
}

// -- Primitives --

Fragment fa_from_char(AutomataContext *ctx, char c) {
    State *start = fa_new_state(ctx);
    State *end = fa_new_state(ctx);
    fa_add_transition(start, end, TRANS_CHAR, c, NULL);
    return (Fragment){start, end};
}

Fragment fa_from_rule(AutomataContext *ctx, char *name) {
    State *start = fa_new_state(ctx);
    State *end = fa_new_state(ctx);
    fa_add_transition(start, end, TRANS_RULE, 0, name);
    return (Fragment){start, end};
}

Fragment fa_concat(Fragment first, Fragment second) {
    // Connect first.end -> second.start with Epsilon
    fa_add_transition(first.end, second.start, TRANS_EPSILON, 0, NULL);
    return (Fragment){first.start, second.end};
}

Fragment fa_union(AutomataContext *ctx, Fragment first, Fragment second) {
    State *start = fa_new_state(ctx);
    State *end = fa_new_state(ctx);
    
    // start -> first.start
    fa_add_transition(start, first.start, TRANS_EPSILON, 0, NULL);
    // start -> second.start
    fa_add_transition(start, second.start, TRANS_EPSILON, 0, NULL);
    
    // first.end -> end
    fa_add_transition(first.end, end, TRANS_EPSILON, 0, NULL);
    // second.end -> end
    fa_add_transition(second.end, end, TRANS_EPSILON, 0, NULL);
    
    return (Fragment){start, end};
}

Fragment fa_star(AutomataContext *ctx, Fragment frag) {
    State *start = fa_new_state(ctx);
    State *end = fa_new_state(ctx);
    
    // start -> frag.start
    fa_add_transition(start, frag.start, TRANS_EPSILON, 0, NULL);
    // frag.end -> start (loop back)
    fa_add_transition(frag.end, start, TRANS_EPSILON, 0, NULL);
    // start -> end (skip)
    fa_add_transition(start, end, TRANS_EPSILON, 0, NULL);
    // frag.end -> end (exit)
    fa_add_transition(frag.end, end, TRANS_EPSILON, 0, NULL);

    return (Fragment){start, end};
}

Fragment fa_plus(AutomataContext *ctx, Fragment frag) {
    State *start = fa_new_state(ctx);
    State *end = fa_new_state(ctx);
    
    // start -> frag.start
    fa_add_transition(start, frag.start, TRANS_EPSILON, 0, NULL);
    // frag.end -> start (loop back)
    fa_add_transition(frag.end, start, TRANS_EPSILON, 0, NULL);
    // frag.end -> end (exit)
    fa_add_transition(frag.end, end, TRANS_EPSILON, 0, NULL);
    
    return (Fragment){start, end};
}

Fragment fa_opt(AutomataContext *ctx, Fragment frag) {
    State *start = fa_new_state(ctx);
    State *end = fa_new_state(ctx);
    
    // start -> frag.start
    fa_add_transition(start, frag.start, TRANS_EPSILON, 0, NULL);
    // start -> end (skip)
    fa_add_transition(start, end, TRANS_EPSILON, 0, NULL);
    // frag.end -> end (exit)
    fa_add_transition(frag.end, end, TRANS_EPSILON, 0, NULL);
    
    return (Fragment){start, end};
}
