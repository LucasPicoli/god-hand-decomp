/* sn-2.95.3-136 matched TU. */
/* C++ for cVecCtor: each arm copies its vector to the address in $a0 and then sets $v0 for itself
 * (0x2955A8, 0x2955B8). A C function that takes the address instead: 33 words differ (of 47). */
#include "godhand/cEmSetPos.h"

extern "C" {
#include "godhand/cRoomSave.h"
#include "godhand/fpu.h"

/* A stored coordinate as a length. The helper is our guess. With "(float)n" in it 26 words differ
 * (of 47): all three shorts are loaded first. */
static __inline__ float storedLen(int n)
{
    float f;

    FPU_FROM_INT(f, n);
    return f * EMSET_POS_SCALE;
}

/* Returns the position of entry no in the room save, or D_00747B00 when there is no such entry. */
__attribute__((section(".text.cEmSetParam_getSetDataPos")))
cVecCtor cEmSetParam_getSetDataPos(cEmSetParam *self, unsigned int no)
{
    cRoomSaveEm *em = cRoomSave_findEm(&D_005E8658, no);

    if (em != 0) {
        cVecCtor v(storedLen(em->pos[0]), storedLen(em->pos[1]), storedLen(em->pos[2]));

        return v;
    }
    return D_00747B00;
}
}
