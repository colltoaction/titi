#ifndef MON_H
#define MON_H

#include "cat.h"

Object mon_tensor_obj(Object A, Object B);
Morphism mon_tensor_mor(Morphism f, Morphism g);
Object mon_unit();
Morphism mon_swap(Object A, Object B);
Morphism mon_copy(Object A);
Morphism mon_merge(Object A);

#endif
