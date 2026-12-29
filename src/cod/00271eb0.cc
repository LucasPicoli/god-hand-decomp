/* sn-2.95.3-136 matched TU. */
/* SN C++ for the block-scoped vector temporaries: as plain C, 428 for 431 instructions. */
extern "C" {

#include "godhand/cEm00.h"
#include "godhand/cEm00Fn.h"
#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/vu0.h"
#include "godhand/sceVu0.h"
#include "godhand/mtx.h"
#include "godhand/capVu0.h"
#include "godhand/cCamera.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cSnd.h"
#include "godhand/effectPos.h"

/* The room the player is in; no header declares it. */
extern unsigned short D_00747A50;

/* The save flags are read a byte at a time: retail tests flag bit 15 as bit 7 of byte 1 (lbu 0x15
 * and dsrl 7 at 0x272144 and 0x272354), hence the (unsigned char *) casts. Words that differ, of
 * 431: flags & 0x8000 gives lw and andi, 4; without topBit, byte 1 & 0x80 is 2 and byte 1 >> 7
 * is 8. */
static __inline__ unsigned long topBit(unsigned long byte)
{
    return byte >> 7;
}

/* The heading away from the wall: the hit point's angle plus pi (0x2722A0..0x2722B8). */
#define WALL_ANGLE(hit) (capVu0Atan2((hit)->x, (hit)->z) + 3.1415927f)

/* angle.h's absf gives 432 instructions for 431; in place (if (diff < 0.0f) diff = -diff), 6 words
 * differ. */
static __inline__ float absTurn(float turn)
{
    return turn < 0.0f ? -turn : turn;
}

/* The whole state, step included. */
static __inline__ void setAction(cEm00 *self, int mode, int phase, int step, int stepArg)
{
    self->mode = mode;
    self->phase = phase;
    self->step = step;
    self->stepArg = stepArg;
}

/* A wall check for an enemy on the move, called by func_0024F638, cEm00_stepKnockBack and
 * func_0025D0B8. dir runs
 * from posA to pos (0x271F38..0x271F50); diff is the turn from rot.y to it (Turn_dest_dir,
 * 0x271FA8), made positive. reach is 2.0 for enemy 0x264, or 4.0 when diff is under pi/2; 4.0
 * for enemy 0x265, or 2.0 under pi/2; 0.7 for the others (0x271FC8..0x272050). A ray from posA,
 * 0.8 up, to pos plus (0.3, 0.8, reach * scale.z) turned to face along dir is cast (0x272104),
 * and if it hits nothing a second one with -0.3 (0x272280); when neither hits, returns 0.
 * On a hit whose flag 2 is set, the enemy faces the hit's vector plus pi, unk1710 is 0.5, the
 * state is mode 1, phase 3, step 0, stepArg 1 (for enemy 0x223, unk1710 0 and step 2), sound
 * 0x107 plays and it returns 2 (0x2722A0..0x272330). On another hit, when D_00747A50 is 0x409,
 * save flag 0x8000 is set and the enemy is between 7.5 and 12 from (-33, -17, -4) on x and z:
 * method 21 with 100, the same turn, effect 0x57, sounds 0xD2 and 0xD3, hitFlash 15, mode 1,
 * phase 3, step 0, stepArg 2, returns 1 (0x2723D4..0x2724B0). Otherwise method 21 with 10,
 * mode 1, phase 4, step 2, stepArg 1 when diff is under pi/2, else 0, and returns 1
 * (0x2724B4..0x27252C). */
__attribute__((section(".text.func_00271EB0")))
unsigned int func_00271EB0(cEm00 *self)
{
    cVec dir;
    cVec hit;
    cVec line[2];
    float m[4][4];
    float ang;
    float diff;
    float reach;
    struct AK_HIT_INFO *info;

    CVEC_ZERO(dir);
    CVEC_ZERO(hit);
    /* The vector's constructor over line[], 1 down to -1 (0x271F10..0x271F34); counting up,
     * 429 instructions for 431. */
    {
        cVec *z = line;
        int i;

        for (i = 1; i != -1; i--)
            VU0_SQC2_VF0(z++, 0x0);
    }
    {
        /* dir = *self->pos - self->posA, as CVEC_SET_SUB, written out for three spellings that
         * only steer (words that differ of 431 without each): r_ bound before the subtraction,
         * retail's addiu s4 at 0x271EF4 (3); the zeroing apart from the subtraction (5); one
         * statement for the copy to ret_, which gives v0 to &self->posA at 0x271F3C (5).
         * CVEC_TEMPS is in this block so c below can reuse the slot (0xB0): declared at the
         * top, 428 instructions for 431. */
        CVEC_TEMPS;
        cVec *a_ = self->pos;
        cVec *b_ = &self->posA;
        cVec *r_ = &ret_;
        cVec *d_;

        VU0_SQC2_VF0_MEM(&tmp_, 0);
        VU0_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);
        VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
        d_ = &dir;
        if (d_ != r_) {
            d_->x = ret_.x;
            d_->y = ret_.y;
            d_->z = ret_.z;
        }
    }
    ang = capVu0Atan2(dir.x, dir.z);
    MtxInitRotY(&m[0][0], ang);
    diff = absTurn(Turn_dest_dir(self->rot.y, ang, 3.1415927f));
    switch (self->emNo) {
    default:
        reach = 0.7f;
        break;
    case 0x264:
        reach = 2.0f;
        if (diff < 1.5707964f)
            reach = 4.0f;
        break;
    case 0x265:
        reach = 4.0f;
        if (diff < 1.5707964f)
            reach = 2.0f;
        break;
    }
    cVec_copy3(&line[0], &self->posA);
    line[1].x = 0.3f;
    line[1].y = 0.8f;
    line[1].z = reach * self->scale.z;
    line[0].y += 0.8f;
    cVec_applyMatrix(&line[1], &m[0][0]);
    CVEC_ADD_TO(line[1], self->pos);
    if (ChkLine(&line[0], &line[1], 0, &hit, 1, 0x124, &info, 1, 0, 0, 0, 0, 1) != 0) {
        if (info->flags & 2) {
            self->rot.y = WALL_ANGLE(&hit);
            self->rot.y = Adjust_theta(self->rot.y);
            self->unk1710 = 0.5f;
            cEm00_setState(self, 1, 3, 1);
            if (self->emNo == 0x223) {
                self->unk1710 = 0.0f;
                /* The state again, now at step 2: retail keeps only the step's store
                 * (0x272300). With self->step = 2 alone, 8 words differ (of 431). */
                setAction(self, 1, 3, 2, 1);
            }
            /* cast: cEm00 starts with cObj's fields */
            cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x107, (struct cObj *)self, 0, 0, 0, 0);
            return 2;
        }
        {
            cVec c;
            int atSpot;

            CVEC_ZERO(c);
            /* Set here: initialized in its declaration, 12 words differ (of 431). */
            atSpot = 0;
            if (D_00747A50 == 0x409
                /* (unsigned char *): the flags are read a byte at a time */
                && topBit(((unsigned char *)&D_00569B70.data->flags)[1])) {
                float d;

                c.x = -33.0f;
                c.y = -17.0f;
                c.z = -4.0f;
                d = capVu0MagnitudeSqXZ(&c.x, &self->pos->x);
                if (d > 56.25f && d < 144.0f)
                    atSpot = 1;
            }
            if (atSpot != 0) {
                /* (char *): the method takes this moved by its delta */
                CEM00_VT(self)->hit((char *)self + CEM00_VT(self)->hitDelta, 100, 0, 1, 0);
                self->rot.y = WALL_ANGLE(&hit);
                self->rot.y = Adjust_theta(self->rot.y);
                SetEffectPos(0, 0x57, 0, self->pos, 1.0f, -1);
                cSnd_SeCall(&D_005FEE00, 2, 0xD2, &self->pos->x, 0, 0);
                cSnd_SeCall(&D_005FEE00, 2, 0xD3, &self->pos->x, 0, 0);
                self->hitFlash = 15.0f;
                /* Written out: with setAction or cEm00_setState(self, 1, 3, 2) here and below,
                 * 9 words differ (of 431). */
                self->mode = 1;
                self->phase = 3;
                self->stepArg = 2;
                self->step = 0;
                return 1;
            }
        }
        /* (char *): the method takes this moved by its delta */
        CEM00_VT(self)->hit((char *)self + CEM00_VT(self)->hitDelta, 10, 0, 1, 0);
        if (diff < 1.5707964f) {
            setAction(self, 1, 4, 2, 1);
        } else {
            setAction(self, 1, 4, 2, 0);
        }
        return 1;
    }
    line[1].x = -0.3f;
    line[1].y = 0.8f;
    line[1].z = reach * self->scale.z;
    cVec_applyMatrix(&line[1], &m[0][0]);
    CVEC_ADD_TO(line[1], self->pos);
    if (ChkLine(&line[0], &line[1], 0, &hit, 1, 0x124, &info, 1, 0, 0, 0, 0, 1) != 0) {
        if (info->flags & 2) {
            self->rot.y = WALL_ANGLE(&hit);
            self->rot.y = Adjust_theta(self->rot.y);
            self->unk1710 = 0.5f;
            cEm00_setState(self, 1, 3, 1);
            if (self->emNo == 0x223) {
                self->unk1710 = 0.0f;
                /* As above. */
                setAction(self, 1, 3, 2, 1);
            }
            cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x107, (struct cObj *)self, 0, 0, 0, 0);
            return 2;
        }
        {
            cVec c;
            int atSpot;

            CVEC_ZERO(c);
            /* Set here: initialized in its declaration, 12 words differ (of 431). */
            atSpot = 0;
            if (D_00747A50 == 0x409
                /* (unsigned char *): the flags are read a byte at a time */
                && topBit(((unsigned char *)&D_00569B70.data->flags)[1])) {
                float d;

                c.x = -33.0f;
                c.y = -17.0f;
                c.z = -4.0f;
                d = capVu0MagnitudeSqXZ(&c.x, &self->pos->x);
                if (d > 56.25f && d < 144.0f)
                    atSpot = 1;
            }
            if (atSpot != 0) {
                /* (char *): the method takes this moved by its delta */
                CEM00_VT(self)->hit((char *)self + CEM00_VT(self)->hitDelta, 100, 0, 1, 0);
                self->rot.y = WALL_ANGLE(&hit);
                self->rot.y = Adjust_theta(self->rot.y);
                SetEffectPos(0, 0x57, 0, self->pos, 1.0f, -1);
                cSnd_SeCall(&D_005FEE00, 2, 0xD2, &self->pos->x, 0, 0);
                cSnd_SeCall(&D_005FEE00, 2, 0xD3, &self->pos->x, 0, 0);
                self->hitFlash = 15.0f;
                self->mode = 1;
                self->phase = 3;
                self->stepArg = 2;
                self->step = 0;
                return 1;
            }
        }
        /* (char *): the method takes this moved by its delta */
        CEM00_VT(self)->hit((char *)self + CEM00_VT(self)->hitDelta, 10, 0, 1, 0);
        if (diff < 1.5707964f) {
            setAction(self, 1, 4, 2, 1);
        } else {
            setAction(self, 1, 4, 2, 0);
        }
        return 1;
    }
    return 0;
}

}
