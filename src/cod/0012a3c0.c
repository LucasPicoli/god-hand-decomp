/* sn-2.95.3-136 matched TU. */
#include "godhand/cGameObj.h"
#include "godhand/cEmManage.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/mtx.h"

/* The box, in self's own frame. */
#define FIRE_BOX_X_MIN   (-32.0f)
#define FIRE_BOX_X_MAX   3.0f
#define FIRE_BOX_HALF_Y  0.5f
#define FIRE_BOX_HALF_Z  3.0f

/* Puts out (cOmbb__clearFire) the first of the room's two bombs that is burning inside the box
 * around self (x from -32 to 3, y within 0.5, z within 3, at the point func_001B8720 gives for the
 * bomb); does nothing when neither is. Retail loads -32, -3, -0.5 and 0.5 into $f23..$f20 before
 * the loop, which takes -fmove-all-movables: without it, 100 words differ (of 109). */
__attribute__((section(".text.func_0012A3C0")))
void func_0012A3C0(cGameObj *self)
{
    cVec loc;
    float inv[16];
    CVEC_TEMPS;
    unsigned int i;
    cOmbb *bomb;

    for (i = 0; i < COMBB_ROOM_NUM; i++) {
        bomb = func_002948C8(&D_005864F0, i);
        if (bomb == 0) {
            continue;
        }
        if (cOmbb_ckFire(bomb) == 0) {
            continue;
        }
        CVEC_ZERO(loc);
        MtxInverse(inv, self->mtx);
        CVEC_SET_APPLY(loc, inv, func_001B8720(bomb));
        if (loc.x < FIRE_BOX_X_MIN || FIRE_BOX_X_MAX < loc.x
            || loc.z < -FIRE_BOX_HALF_Z || FIRE_BOX_HALF_Z < loc.z
            || loc.y < -FIRE_BOX_HALF_Y || FIRE_BOX_HALF_Y < loc.y) {
            continue;
        }
        cOmbb__clearFire(bomb);
        return;
    }
}
