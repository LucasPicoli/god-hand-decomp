/* sn-2.95.3-136 matched TU. */
#include "godhand/cModel.h"
#include "godhand/cObjBase.h"
#include "godhand/cEvent.h"
#include "godhand/globals.h"
#include "godhand/ptrVec.h"

/* Set CMODEL_F_SHOWN (skip the view test) on the object of list whose name equals str: up to
 * 8 characters packed into a 64-bit key, the first in the low byte. */
static inline void showByName(PtrVecRef *list, signed char *str)
{
    long key = 0;
    int i;
    cModel *om;

    for (i = 0; i < 8 && str[i] != 0; i++)
        /* (long): the key is 64 bits */
        key |= (long)str[i] << (i * 8);
    /* cObjBaseArray_SearchOM takes the list's handle as char * (0014fd98.c). */
    om = cObjBaseArray_SearchOM((char *)list, key);
    if (om != 0)
        om->objFlags |= CMODEL_F_SHOWN;
}

/* Sets CMODEL_F_SHOWN on the objects named at D_0044AC28 and D_0044AC30, then passes
 * func_002990A0, which clears the bit on the same two, to func_00297B60 on the event player.
 * In retail that method only calls a stripped hook (jal 0 at 0x297B6C). */
__attribute__((section(".text.func_00298F88")))
void func_00298F88(void)
{
    /* The list is passed in: naming D_00754C58 inside the helper gives 67 for 69
     * instructions. */
    showByName(&D_00754C58, D_0044AC28);
    showByName(&D_00754C58, D_0044AC30);
    func_00297B60(&D_00586AF0, func_002990A0);
}
