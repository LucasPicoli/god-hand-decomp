/* sn-2.95.3-136 matched TU. */
#include "godhand/pl00.h"
#include "godhand/player.h"
#include "godhand/cEmManage.h"
#include "godhand/cActionButton.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/capVu0.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"
#include "godhand/cVec.h"

/* Offer the jump-down button when a face with flag 0x20 is just ahead of the player, and keep
 * the start point and heading of the jump. */
__attribute__((section(".text.SetActionJumpDown")))
void SetActionJumpDown(void)
{
    pl00 *pl = (pl00 *)Getplayer();     /* cast: the player is a pl00, which begins with cGameObj */
    cVec from;
    cVec to;
    cVec hit;
    cVec nrm;
    float m[16];
    cVec pos;
    struct AK_HIT_INFO *face;
    float ang;

    if (pl->base.hp <= 0 || Obj0000_IsSet_Field_15F4_Bit_400000_10B698(pl)
        || D_005864F0.slotWait > 0 || cEmManage_CkPlCatched(&D_005864F0)) {
        return;
    }
    cVec_zero(&from);
    cVec_zero(&to);
    cVec_zero(&hit);
    cVec_zero(&nrm);
    from.x = 0.0f;
    from.y = 0.5f;
    from.z = -0.5f;
    to.x = 0.0f;
    to.y = 0.5f;
    to.z = 1.0f;
    cVec_applyMatrix(&from, pl->base.mtx);
    cVec_applyMatrix(&to, pl->base.mtx);
    if (ChkLine(&from, &to, &hit, &nrm, 1, 0, &face, 1, 0, 0, 0, 0, 1) == 0) {
        return;
    }
    if ((face->flags & 0x20) == 0) {
        return;
    }
    cVec_zero(&pos);
    ang = capVu0Atan2(-nrm.x, -nrm.z);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = -0.5f;
    MtxInitRotY(m, ang);
    cVec_applyMatrix(&pos, m);
    {
        /* pos += hit; the address is formed before the load (0x2DCC44), as operator+= binds this */
        cVec *dst = &pos;

        VU0_VADD_XYZ_IP_TO(dst, 0, &hit);
    }
    pos.y = pl->base.pos->y;
    CVEC_ASSIGN_VEC(pl->jumpPos, pos);
    pl->jumpAngle = ang;
    cActionButton_set(&D_00568288, 4, 9, 0, func_002DCCD0, 0, 0);
}
