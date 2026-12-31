/* sn-2.95.3-136 matched TU. */
#include "godhand/cCamera.h"
#include "godhand/cCamManager.h"
#include "godhand/cModelSetup.h"
#include "godhand/drawQueue.h"
#include "godhand/fpu.h"
#include "godhand/sceVu0.h"

/* The draw priority of pos: ten times its depth in the current camera, truncated, 0 when behind,
 * shifted right by the queue's depthShift. */
__attribute__((section(".text.func_0031A6B0")))
int func_0031A6B0(void *queue, cVec *pos)
{
    cVec v;
    unsigned int level;
    float depth;

    sceVu0ApplyMatrix(&v, D_005CAFF0[0]->mtx[0], pos);
    depth = v.w * 10.0f;
    level = fpu_truncNonNegAt(&depth);
    return level >> ((DrawQueue *)queue)->depthShift;
}
