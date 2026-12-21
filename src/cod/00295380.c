/* sn-2.95.3-136 matched TU. */
#include "godhand/cEmSetParam.h"
#include "godhand/cRoomSave.h"
#include "godhand/fpu.h"

extern cRoomSaveEm *cRoomSave_findEm(cRoomSave *self, unsigned int id);

/* Stores pos (in 1/20 units) into the room-save record of enemy `no`, if it has one. */
__attribute__((section(".text.cEmSetParam_updateSetDataPos")))
void cEmSetParam_updateSetDataPos(cEmSetParam *self, unsigned int no, float *pos)
{
    cRoomSaveEm *em;
    float t;

    /* cRoomSave *: cEmSetParam.h types the object cEmSetTable; it's the room save */
    em = cRoomSave_findEm((cRoomSave *)&D_005E8658, no);
    if (em != 0) {
        t = pos[0] * 20.0f;
        FPU_CVT_W_S(t, t);
        FPU_MFC1(em->pos[0], t);
        t = pos[1] * 20.0f;
        FPU_CVT_W_S(t, t);
        FPU_MFC1(em->pos[1], t);
        t = pos[2] * 20.0f;
        FPU_CVT_W_S(t, t);
        FPU_MFC1(em->pos[2], t);
    }
}
