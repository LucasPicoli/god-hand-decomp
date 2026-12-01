/* TU: cOmb3 [object] - recovered C++ class. */
#include "godhand/cOmb3.h"

__attribute__((section(".text.cOmb3_SetPointTbl")))
void cOmb3_SetPointTbl(cOmb3 *self, cVec *tbl, unsigned short num) {
    self->nodes = tbl;
    self->nodeNum = num;
}
