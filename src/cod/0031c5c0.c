/* sn-2.95.3-136 matched TU. */
#include "godhand/gameWork.h"
#include "godhand/mtx.h"
#include "godhand/player.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/cCamManager.h"
#include "godhand/cPlCamera.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

/* Puts the player at the start point (0.2 above it), facing the start angle, clears bit 0x40 of
 * flags598 and bit 0x8000 of flags5E4, and sets the camera to the normal zoom-out mode. Outside
 * room GAMEWORK_ROOM_NOPLAYER, a line test 5.0 downward first moves the height to what it hits. */
__attribute__((section(".text.func_0031C5C0")))
void func_0031C5C0(void)
{
    cGameObj *pl = Getplayer();
    cVec pos;
    cVec to;
    float angle;

    cVec_set4(&pos, 0.0f, 0.0f, 0.0f, 1.0f);
    pos.x = D_007474A0.startPos[0];
    pos.y = D_007474A0.startPos[1] + 0.2f;
    pos.z = D_007474A0.startPos[2];
    angle = D_007474A0.startAngle;
    D_007474A0.flags598 &= ~0x40;
    D_007474A0.flags5E4 &= ~0x8000;
    /* never true: retail tests both bounds with && (0x31C634, 0x31C680) */
    if (angle < -3.1415927f && angle > 3.1415927f) {
        angle = 0.0f;
    }
    if (D_007474A0.room != GAMEWORK_ROOM_NOPLAYER) {
        CVEC_COPY(to, &pos);
        to.y -= 5.0f;
        if (ChkLine(&pos, &to, &to, 0, 2, 0, 0, 0, 0, 0, 0, 0, 1) != 0) {
            pos.y = to.y;
        }
    }
    /* Component copies: with cVec_copy3, 134 for 135 (pos), 137 for 135 (posA) and 139 for 135
     * (both matrices) instructions. */
    pl->pos->x = pos.x;
    pl->pos->y = pos.y;
    pl->pos->z = pos.z;
    pl->rot.y = angle;
    pl->rot.x = 0.0f;
    pl->rot.z = 0.0f;
    pl->posA.x = pos.x;
    pl->posA.y = pos.y;
    pl->posA.z = pos.z;
    pl->mtx[12] = pos.x;
    pl->mtx[13] = pos.y;
    pl->mtx[14] = pos.z;
    pl->mtxLocal[12] = pos.x;
    pl->mtxLocal[13] = pos.y;
    pl->mtxLocal[14] = pos.z;
    MtxInitTransVec(pl->mtx, &pl->pos->x);
    MtxMulRotVec(pl->mtx, pl->mtx, &pl->rot, pl->rotOrder);
    /* a cGameObj begins with its cModel fields */
    cModel_calcParts((cModel *)pl);
    cPlCamera_SetNormalZoomOutMode(&D_00463050.player, 0, 0);
}
