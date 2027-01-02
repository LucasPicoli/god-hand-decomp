/* sn-2.95.3-136 matched TU. */
#include "godhand/cActionButton.h"
#include "godhand/cEmManage.h"
#include "godhand/cGameObj.h"
#include "godhand/cOmScripted.h"
#include "godhand/cSnd.h"
#include "godhand/cVec.h"
#include "godhand/angle.h"
#include "godhand/capVu0.h"
#include "godhand/mtx.h"
#include "godhand/player.h"

/* Start the piece moving from mtx, with the scale reset to 1. This helper and the others here are
 * our guess at how the code was split. */
static __inline__ void debris_launch(cOmBreakDebris *rec, float *mtx, cVec *vel, cVec *spin,
                                     float gravity)
{
    cVec scale;

    Obj0000_Set_Byte_54(rec, 1);
    Obj0000_Set_Field_50_173998(rec, mtx);
    ForwardVec3At30_147C60(rec, mtx);
    func_00147C88(&rec->rot, mtx, 0);
    /* (char *): the three take the record as bytes (objField.h) */
    CopyVec3ToField20_173908((char *)rec, &vel->x);
    CopyVec3ToField30_173938((char *)rec, &spin->x);
    cVec_set4(&scale, 1.0f, 1.0f, 1.0f, 1.0f);
    CopyVec3ToField40_173968((char *)rec, &scale.x); /* (char *): as above */
    rec->gravity = gravity;
}

/* Build the matrix the piece is drawn with from its rotation, position and scale. */
static __inline__ void debris_buildMtx(cOmBreakDebris *rec)
{
    float mtx[16];

    MtxInitRotVec(mtx, &rec->rot, 0);
    CopyVec3ToField30_147C40(mtx, &rec->pos);
    MtxMulScaleVec(mtx, mtx, &rec->scale);
    MtxCopy(rec->mtx, mtx);
}

/* Both take self: retail addresses the two vectors as self + 0x630 and self + 0x640 (0x1A67A4,
 * 0x1A67E0) while the record itself is in $s1. With the record, 328 for 327 instructions. */
static __inline__ void debris_move(cOmScripted *self, const cVec *step)
{
    VU0_VADD_XYZ_IP(&self->debris.pos, 0, step);
}

static __inline__ void debris_turn(cOmScripted *self, const cVec *step)
{
    /* formed before the sum and passed on (0x1A67DC, 0x1A67F4); without it, 5 words differ
     * (of 327) */
    cVec *rot = &self->debris.rot;

    VU0_VADD_XYZ_IP(&self->debris.rot, 0, step);
    Adjust_theta_vec(&rot->x);
}

/* One step of the fall: move and turn the piece at the frame's speed rate, rebuild its matrix, add
 * gravity, and switch it off once it falls faster than 1000. */
static __inline__ void debris_update(cOmScripted *self, cOmBreakDebris *rec, float rate)
{
    cVec step;
    cVec tmp;
    /* One pointer for both products: retail forms it once (0x1A6774) and reads through it twice
     * (0x1A6798, 0x1A67D4). With &tmp at each read, 14 words differ (of 327). */
    const cVec *t = &tmp;

    VU0_LQC2_SQC2_MEM(4, &tmp, &rec->vel);
    VU0_VSCALE_XYZ_MEM(&tmp, 0, rate);
    CVEC_COPY(step, t);
    debris_move(self, &step);
    VU0_LQC2_SQC2_MEM(4, &tmp, &rec->spin);
    VU0_VSCALE_XYZ_MEM(&tmp, 0, rate);
    CVEC_COPY(step, t);
    debris_turn(self, &step);
    debris_buildMtx(rec);
    rec->vel.y += rec->gravity * rate;
    if (rec->vel.y < -1000.0f) {
        Obj0000_Set_Byte_54(rec, 0);
    }
}

/* 1 when y is at floorY or below it. unsigned char: retail builds the answer as a flag and masks it
 * with 0xFF where it is tested (0x1A6890 to 0x1A689C). As int, 326 for 327 instructions. */
static __inline__ unsigned char isAtOrBelow(float y, float floorY)
{
    if (!(y <= floorY)) { /* c.le.s at 0x1A6888 */
        return 0;
    }
    return 1;
}

/* The scripted object up to its sequence, by seqState. 0 clears the flags and goes on to 1, which
 * waits for the hit that uses up the hp. 3 throws child 1 as debris, when there is one, and goes
 * on to 2, which runs the debris until it is level with the object: then it is laid 0.05 above
 * it, turned by pi / 2, with sound 0x97, and the state becomes OMSCRIPTED_SEQ_READY. There the
 * action button that starts the sequence is offered while the player is within 3 units.
 * OMSCRIPTED_SEQ_RUN and any other state do nothing. */
__attribute__((section(".text.func_001A6558")))
void func_001A6558(cOmScripted *self)
{
    switch (self->seqState) {
    case 0:
        self->dead = 0;
        self->seqState = 1;
        self->rewarded = 0;
        /* fallthrough */
    case 1:
        if (self->dead == 1) {
            self->seqState = 3;
        }
        break;
    case 3: {
        int frame[3];                   /* cOmBase_childAt's store (0x1A65D8) */

        if (cOmBase_childAt(&self->base, frame, 1) != 0) {
            cVec vel;
            cVec spin;

            cOmBase_childAt(&self->base, frame, 1)->partFlags |= CPARTS_NO_LOCAL;
            cOmBase_childAt(&self->base, frame, 1)->partFlags |= CPARTS_NO_PARENT;
            cVec_set4(&vel, 0.0f, 0.0f, 0.02f, 1.0f);
            cVec_set4(&spin, 0.017453292f, 0.0f, 0.0f, 1.0f);
            debris_launch(&self->debris, cOmBase_childAt(&self->base, frame, 1)->mtx, &vel, &spin,
                          -0.02f);
        }
    }
        self->seqState = 2;
        /* fallthrough */
    case 2:
        if (GetField_54_173900(&self->debris) == 1) {
            float rate = cEmManage_GetSpeedRate(&D_005864F0);

            debris_update(self, &self->debris, rate);
        }
        {
            /* (cGameObj *), here and below: a cOmBase starts with cGameObj's fields */
            cVec *floor = cGameObj_vLockOn((cGameObj *)self);
            cVec pos;

            CVEC_COPY(pos, &self->debris.pos);
            if (isAtOrBelow(pos.y, floor->y)) {
                cVec landed;
                cVec rot;

                CVEC_COPY(landed, &self->debris.pos);
                landed.y = cGameObj_vLockOn((cGameObj *)self)->y + 0.05f;
                cVec_set4(&rot, 1.5707964f, 0.0f, 0.0f, 1.0f);
                cVec_copy3(&self->debris.pos, &landed);
                cVec_copy3(&self->debris.rot, &rot);
                Adjust_theta_vec(&self->debris.rot.x);
                debris_buildMtx(&self->debris);
                self->seqState = OMSCRIPTED_SEQ_READY;
                /* (cObj *): a cOmBase starts with cObj's fields */
                cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x97, (cObj *)self, 0, 0, 0, 0);
            }
        }
        break;
    case OMSCRIPTED_SEQ_READY: {
        cVec *playerPos = cGameObj_vLockOn(Getplayer());
        cVec *pos = cGameObj_vLockOn((cGameObj *)self);
        cVec d;
        cVec tmp_;

        CVEC_INIT_SUB_SPLIT_COPY(d, tmp_, playerPos, pos);
        if (capVu0LengthSq(&d) < 9.0f) {
            /* (int): the handler gets self back as its argument */
            cActionButton_set(&D_00568288, 4, 2, 0, cOmScripted_startSeq, (int)self, 0);
        }
        break;
    }
    case OMSCRIPTED_SEQ_RUN:
        break;
    }
}
