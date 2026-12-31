/* TU: cParts - recovered C++ class. */
#include "godhand/cModelFn.h"

__attribute__((section(".text.cParts_setRotationOrder")))
void cParts_setRotationOrder(void *self, int order) {
    ((cModel *)self)->rotOrder = order; /* (cModel *): callers pass any model object */
}
