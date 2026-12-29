/* sn-2.95.3-136 matched TU. */
#include "godhand/cObj.h"
#include "godhand/globals.h"

/* Sets COBJ_F_SUSPEND and CMODEL_F_SHOWN on obj when the byte of D_003C0548 that goes with
 * its actor id is 0: entry idx for id 0x3DA, entries 0, 1 and 2 for ids 0x2A2, 0x2A3 and
 * 0x2A6. A null obj and any other id are left alone. */
__attribute__((section(".text.func_00298EF8")))
void func_00298EF8(cObj *obj, unsigned char idx)
{
    if (obj == 0)
        return;
    /* Each arm has its own test, which retail merges into the one branch at 0x298F68; with
     * the byte loaded into a variable for a shared test, 24 words differ (of 35). */
    switch (obj->actorId) {
    case 0x3DA:
        if (D_003C0548[idx] != 0)
            return;
        break;
    case 0x2A2:
        if (D_003C0548[0] != 0)
            return;
        break;
    case 0x2A3:
        if (D_003C0548[1] != 0)
            return;
        break;
    case 0x2A6:
        if (D_003C0548[2] != 0)
            return;
        break;
    default:
        return;
    }
    obj->objFlags |= COBJ_F_SUSPEND | CMODEL_F_SHOWN;
}
