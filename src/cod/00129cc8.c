/* sn-2.95.3-136 matched TU. */
#include "godhand/pl00.h"
#include "godhand/cActionButton.h"
#include "godhand/cGameObj.h"
#include "godhand/cOm60.h"
#include "godhand/cVec.h"
#include "godhand/mtx.h"
#include "godhand/player.h"
#include "godhand/ptrVec.h"
#include "godhand/sceVu0.h"

/* ret = m * *v, with tmp as the copy of *v that is transformed. The name is ours. */
static __inline__ void mulMtx(const void *m, const cVec *v, cVec *tmp, cVec *ret)
{
    VU0_LQC2_SQC2_MEM(4, tmp, v);
    sceVu0ApplyMatrix(tmp, m, tmp);
    VU0_LQC2_SQC2_MEM(4, ret, tmp);
}

/* Offer the bomb kick when a bomb that nobody holds lies in the box in front of the player (in
 * the player's frame: x within 0.5, z from -0.5 to 2, y from -0.5 to 1.5). Returns 1 when it calls
 * SetActionKickBomb; 0 when the player carries something to throw or no bomb is there. */
__attribute__((section(".text.func_00129CC8")))
int func_00129CC8(pl00 *self)
{
    cVec loc;
    float inv[16];
    CVEC_TEMPS;
    void **it;
    void **end;

    CVEC_ZERO(loc);
    if (self->sub6A0 != 0) {
        return 0;
    }
    MtxInverse(inv, self->base.mtx);
    end = D_00754C58.v->end;
    it = D_00754C58.v->begin;
    while (it != end) {
        /* Two statements: retail loads through a copy of the old it (0x129D60). */
        void **cur = it++;
        cGameObj *obj = *cur;

        if (obj->objFlags & GAMEOBJ_OBJ_SUSPEND) {
            continue;
        }
        if (obj->objFlags & GAMEOBJ_OBJ_SKIP) {
            continue;
        }
        if ((cGameObj_idInRange(obj, 0x300, 0x500) & 0xFF) == 0) {
            continue;
        }
        /* ^, as some id tests in main are (00260890.c:25); with != the id is kept in a saved
         * register, 125 instructions for 122. */
        if ((obj->actorId ^ COM60_ID_BOMB) != 0) {
            continue;
        }
        /* (cOm60 *): the bomb is a cOm60 */
        if (cOm60_ckParent((cOm60 *)obj) != 0) {
            continue;
        }
        mulMtx(inv, obj->pos, &tmp_, &ret_);
        cVec_copy3(&loc, &ret_);
        if (loc.x < -0.5f || 0.5f < loc.x) {
            continue;
        }
        if (loc.z < -0.5f || 2.0f < loc.z) {
            continue;
        }
        if (loc.y < -0.5f || 1.5f < loc.y) {
            continue;
        }
        SetActionKickBomb();
        return 1;
    }
    return 0;
}
