/* TU: cOmItem [object] - recovered C++ class. */
#include "godhand/cOmEntry.h"

__attribute__((section(".text.cOmItem_setGetRangeLong")))
void cOmItem_setGetRangeLong(void *a0, int a1) {
    if (a1 == 1) {
        *(unsigned char *)((char *)a0 + 0x676) = *(unsigned char *)((char *)a0 + 0x676) | 0x4;
    } else {
        *(unsigned char *)((char *)a0 + 0x676) = *(unsigned char *)((char *)a0 + 0x676) & 0xFB;
    }
}

__attribute__((section(".text.cOmItem_setScrCheck")))
void cOmItem_setScrCheck(void *a0, int a1) {
    if (a1 == 1) {
        *(unsigned char *)((char *)a0 + 0x676) = *(unsigned char *)((char *)a0 + 0x676) | 0x1;
    } else {
        *(unsigned char *)((char *)a0 + 0x676) = *(unsigned char *)((char *)a0 + 0x676) & 0xFE;
    }
}

__attribute__((section(".text.cOmItem_setFixPos")))
void cOmItem_setFixPos(cOmEntry *self, const cVec *pos)
{
    CVCALL_FN(&self->base, 14, cOmBaseVecFn)(CVCALL_THIS(&self->base, 14), pos);
    self->state |= 1 << OMENTRY_FIX_POS_BIT;
}
