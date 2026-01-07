#include "mon.h"
#include "core/node_ops.h"
#include "core/node_print.h"

int yylineno = 0;
char *yytext = "";

int main() {
    // Define objects (types)
    Object A = nscalar("A", 0);
    Object B = nscalar("B", 0);
    Object C = nscalar("C", 0);

    // Define morphisms (programs)
    Morphism f = nnew(N_MAP);
    f->tag = strdup("program_f");
    f->anchor = strdup("f");
    // ... just a simple labeled morphism for now

    Morphism g = nnew(N_MAP);
    g->tag = strdup("program_g");
    g->anchor = strdup("g");

    // "Proof by construction": Compose programs and tensor them
    Morphism h = cat_compose(f, g);
    Morphism c = mon_copy(A);
    Morphism s = mon_swap(A, B);
    
    // Construct a more complex diagram
    Morphism diagram = cat_compose(c, mon_tensor_mor(h, s));

    printf("--- # Proof of Program by Construction (Low-Level)\n");
    nyaml(diagram, 0, 0);
    printf("\n");

    return 0;
}
