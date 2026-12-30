/* sn-2.95.3-136 */
#include "include_asm.h"
#include "godhand/cCollisionSolid.h"

#include "godhand/cGameObj.h"
#include "godhand/sceVu0.h"
#include "godhand/mtx.h"

#define EYE_HEIGHT      0.5f
#define LINE_HIT_MASK   0x124

/* Nonzero when something blocks the line from the object's eye to dist ahead of it. */
__attribute__((section(".text.func_00275888")))
int func_00275888(cGameObj *self, float dist)
{
    cVec eye;
    cVec ahead;
    float mtx[16] __attribute__((aligned(16)));

    cVec_zero(&eye);
    cVec_zero(&ahead);
    MtxInitRotY(mtx, self->rot.y);
    CopyVec3ToField30_147C40(mtx, self->pos);
    eye.x = 0.0f;
    eye.y = EYE_HEIGHT;
    eye.z = 0.0f;
    ahead.x = 0.0f;
    ahead.y = EYE_HEIGHT;
    ahead.z = dist;
    cVec_applyMatrix(&eye, mtx);
    cVec_applyMatrix(&ahead, mtx);
    if (ChkLine(&eye, &ahead, 0, 0, 1, LINE_HIT_MASK, 0, 1, 0, 0, 0, 0, 1) == 0) {
        return 0;
    }
    return 1;
}
