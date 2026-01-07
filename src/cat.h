#ifndef CAT_H
#define CAT_H

#include "node.h"

typedef Node* Object;
typedef Node* Morphism;

Morphism cat_id(Object A);
Morphism cat_compose(Morphism f, Morphism g);

#endif
