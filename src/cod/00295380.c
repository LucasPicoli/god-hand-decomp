/* sn-2.95.3-136 matched TU. */
#include "godhand/cEmSetParam.h"
#include "godhand/cRoomSave.h"
#include "godhand/fpu.h"

extern cRoomSaveEm *cRoomSave_findEm(cRoomSave *self, unsigned int id);

/* Stores pos into the room-save record of enemy no, in 1/20 units, if the room has a record
 * for it. */
__attribute__((section(".text.cEmSetParam_updateSetDataPos")))
void cEmSetParam_updateSetDataPos(cEmSetParam *self, unsigned int no, float *pos)
{
    cRoomSaveEm *em;
    float t;

    /* cRoomSave *: cEmSetParam.h types the object cEmSetTable; it's the room save */
    em = cRoomSave_findEm((cRoomSave *)&D_005E8658, no);
    if (em != 0) {
        t = pos[0] * EMSET_POS_PER_UNIT;
        FPU_CVT_W_S(t, t);
        FPU_MFC1(em->pos[0], t);
        t = pos[1] * EMSET_POS_PER_UNIT;
        FPU_CVT_W_S(t, t);
        FPU_MFC1(em->pos[1], t);
        t = pos[2] * EMSET_POS_PER_UNIT;
        FPU_CVT_W_S(t, t);
        FPU_MFC1(em->pos[2], t);
    }
}
