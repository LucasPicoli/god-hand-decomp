/* sn-2.95.3-136 matched TU. */

#include "godhand/cEm00.h"
#include "godhand/cEmManage.h"
#include "godhand/cCamera.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"
#include "godhand/mtx.h"
#include "godhand/cVec.h"


#define EM_CATCH_NEAR_PHASE 0x3B /* the enemy sent to the spot (0x293614, 0x293678) */
#define EM_CATCH_FAR_PHASE  0x3C /* the other one (0x2936B4) */

/* unk560 holds cEmActor pointers; these two are read through cEm00's fields. */
#define PAIR_EM(self, i) ((cEm00 *)(self)->unk560[i])

/* Sends the two enemies in unk560[0] and unk560[1] to a spot near the player together. Returns 0
 * when either is missing (0x29316C, 0x293178), has hp <= 0 (0x293184, 0x293194), has mode set
 * (0x2931A0, 0x2931AC) or seqFlags & 0x90C (0x2931BC, 0x2931CC), when cEmManage_CkPlCatched is
 * true (0x2931E0), when D_005CB010 is set (0x2931F0), or when ChkLine hits. The first line runs
 * from 0.5 above the player to (-2, 0.5, 15) in the player's frame (0x2932C0). The spot is 12
 * along it, at the player's height (0x293388). The second runs from 0.5 above the spot along yaw,
 * which is 90 degrees off the direction from the player to the spot (0x293410..0x293428), for 1.8
 * times unk560[0]'s z scale plus 2 (0x2934EC). irand picks which enemy goes to
 * EM_CATCH_NEAR_PHASE at the spot (0x2935E4); the other goes to EM_CATCH_FAR_PHASE at
 * spot + unit(spot) * 1.8, at the player's height (0x293528..0x2935DC, 0x2936B4). unit() is taken
 * of the spot's world position, not of a direction, as in retail. The two phase names are ours.
 * Then unk5A0..unk5A5 are cleared and it returns 1 (0x2936C8..0x2936E0). */
__attribute__((section(".text.func_00293138")))
int func_00293138(cEmManage *self)
{
    cVec at;
    cVec mate;
    cVec from;
    cVec to;
    CVEC_TEMPS;
    float rotY[16];
    cVec tmp2;
    float yaw;
    cVec *held;

    if (PAIR_EM(self, 0) == 0)
        return 0;
    if (PAIR_EM(self, 1) == 0)
        return 0;
    if (PAIR_EM(self, 0)->hp <= 0)
        return 0;
    if (PAIR_EM(self, 1)->hp <= 0)
        return 0;
    if (PAIR_EM(self, 0)->mode != 0)
        return 0;
    if (PAIR_EM(self, 1)->mode != 0)
        return 0;
    if (PAIR_EM(self, 0)->seqFlags & 0x90C)
        return 0;
    if (PAIR_EM(self, 1)->seqFlags & 0x90C)
        return 0;
    if (cEmManage_CkPlCatched(&D_005864F0))
        return 0;
    if (D_005CB010)
        return 0;

    cVec_zero(&at);
    cVec_zero(&mate);
    cVec_zero(&from);
    cVec_zero(&to);
    cVec_copy3(&from, Getplayer()->pos);
    from.y += 0.5f;
    to.x = -2.0f;
    to.y = 0.5f;
    to.z = 15.0f;
    cVec_applyMatrix(&to, Getplayer()->mtx);
    if (ChkLine(&from, &to, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 1))
        return 0;

    /* at = to - from, with the return slot bound first; CVEC_SET_SUB(at, &to, &from) instead: 11
     * words differ (of 375) */
    {
        cVec *r_ = &ret_;

        CVEC_INIT_SUB(*r_, &to, &from);
        cVec_copy3(&at, &ret_);
    }
    /* unit(at), through tmp_ and ret_; cVec_unitOf(&at, &at) instead: 365 for 375 instructions */
    cVec_unitOf(&tmp_, &at);
    CVEC_COPY(ret_, &tmp_);
    cVec_copy3(&at, &ret_);
    CVEC_MUL_SCALAR(at, 12.0f);
    CVEC_ADD_TO(at, &from);
    at.y = Getplayer()->pos->y;

    /* dir = at - pos, flattened; yaw is a quarter turn off it. */
    cVec_zero(&ret_);
    VU0_ZERO_VSUB_XYZ_MEM(&tmp2, 0, &at, Getplayer()->pos);
    CVEC_COPY(tmp_, &tmp2);
    ret_.x = tmp_.x;
    ret_.z = tmp_.z;
    ret_.y = 0.0f;
    yaw = Adjust_theta(capVu0Atan2(ret_.x, ret_.z) - 1.5707964f);
    MtxInitRotY(rotY, yaw);

    cVec_copy3(&from, &at);
    from.y += 0.5f;
    to.x = 0.0f;
    to.y = 0.5f;
    to.z = PAIR_EM(self, 0)->scale.z * 1.8f + 2.0f;
    cVec_applyMatrix(&to, rotY);
    CVEC_ADD_TO(to, &at);
    if (ChkLine(&from, &to, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 1))
        return 0;

    /* mate = to - from, overwritten unread by mate = unit(at): retail stores both
     * (0x29351C..0x293524, 0x293598..0x2935A0). */
    VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, &to, &from);
    CVEC_COPY(tmp2, &tmp_);
    cVec_copy3(&mate, &tmp2);
    cVec_unitOf(&tmp_, &at);
    CVEC_COPY(tmp2, &tmp_);
    cVec_copy3(&mate, &tmp2);
    /* the two copies below compare against held and read mate by name (0x293630, 0x293694);
     * cVec_copy3, CVEC_PUT or CVEC_ASSIGN_ARG there: 376 for 375 instructions */
    held = &mate;
    CVEC_MUL_SCALAR(mate, 1.8f);
    CVEC_ADD_TO(mate, &at);
    mate.y = Getplayer()->pos->y;

    if (irand() & 1) {
        cVec_copy3(&PAIR_EM(self, 0)->unk580, &at);
        cEm00_setState(PAIR_EM(self, 0), 0, EM_CATCH_NEAR_PHASE, 0);
        {
            cVec *d_ = &PAIR_EM(self, 1)->unk580;

            if (d_ != held) {
                d_->x = mate.x;
                d_->y = mate.y;
                d_->z = mate.z;
            }
        }
        cEm00_setState(PAIR_EM(self, 1), 0, EM_CATCH_FAR_PHASE, 0);
    } else {
        cVec_copy3(&PAIR_EM(self, 1)->unk580, &at);
        cEm00_setState(PAIR_EM(self, 1), 0, EM_CATCH_NEAR_PHASE, 0);
        {
            cVec *d_ = &PAIR_EM(self, 0)->unk580;

            if (d_ != held) {
                d_->x = mate.x;
                d_->y = mate.y;
                d_->z = mate.z;
            }
        }
        cEm00_setState(PAIR_EM(self, 0), 0, EM_CATCH_FAR_PHASE, 0);
    }
    /* retail stores 0x5A2 to 0x5A5, then 0x5A0 and 0x5A1 (0x2936C8..0x2936E0); with the stores
     * written from unk5A0 up, 6 words differ */
    self->unk5A3 = 0;
    self->unk5A4 = 0;
    self->unk5A5 = 0;
    self->unk5A0 = 0;
    self->unk5A1 = 0;
    self->unk5A2 = 0;
    return 1;
}
