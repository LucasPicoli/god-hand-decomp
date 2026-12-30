/* cygnus-2.96 matched TU. */

#include "godhand/cMessage.h"

__attribute__((section(".text.func_002B22E8")))
void func_002B22E8(cMessageWin *a0, cMessageWin *a1, cMessageWin *a2, short a3, unsigned short a4) {
    if (a1 != 0) a1->next = a0;
    if (a2 != 0) a2->prev = a0;
    a0->prev = a1;
    a0->next = a2;
    a0->prio = a3;
    a0->workId = a4;
}
