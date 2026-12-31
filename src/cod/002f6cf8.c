/* sn-2.95.3-136 matched TU. */
#include "godhand/espSys.h"
#include "godhand/cCamera.h"
#include "godhand/cCamManager.h"
#include "godhand/cNode.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/rand.h"

/* Places the node at the camera's target (or eye) plus a random offset of up to the data's ofsX
 * on each axis, seeded from 0x220. */
__attribute__((section(".text.func_002F6CF8")))
int func_002F6CF8(EspJitterNode *self)
{
    espSpawn *data = self->anim.data;
    cVec pos;
    cVec arg;
    float dx, dy, dz;
    float range;
    float rangeY;
    int atTarget;

    range = data->ofsX;
    FPU_ABS_S(range);
    self->range = range;
    rangeY = data->ofsY;
    FPU_ABS_S(rangeY);
    self->rangeY = rangeY;
    atTarget = data->u.jitter.atTarget;
    self->seed = self->anim.seed;
    self->atTarget = atTarget;
    CVEC_ZERO(pos);
    if (atTarget) {
        cVec_copy3(&pos, &D_005CAFF0[0]->target);
    } else {
        cVec_copy3(&pos, &D_005CAFF0[0]->eye);
    }
    dx = func_0031D168(&self->seed, -self->range, self->range);
    dy = func_0031D168(&self->seed, -self->range, self->range);
    dz = func_0031D168(&self->seed, -self->range, self->range);
    pos.x += dx;
    pos.y += dy;
    pos.z += dz;
    CVEC_COPY(arg, &pos);
    cNode_setTranslationFromWorld(&self->anim.base, &arg.x);
    return 1;
}
