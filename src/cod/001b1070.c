/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmTwoVol.h"
#include "godhand/angle.h"
#include "godhand/effectPos.h"
#include "godhand/cObjSimple.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cEmManage.h"
#include "godhand/cObjBase.h"
#include "godhand/cModel.h"
#include "godhand/cSnd.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"

/* cVec r = *a * s; with the returned copy read through t_ (0x1B1150 lqc2 $vf4,0($a1)). With
 * cVec.h's CVEC_INIT_MUL_S, which binds s first, 332 instructions for 330. */
#define CVEC_INIT_MUL(r, a, s)                                  \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *t_ = &tmp_;                                       \
                                                                \
        VU0_LQC2(4, a_, 0);                                     \
        VU0_SQC2_MEM(4, &tmp_, 0);                              \
        VU0_VSCALE_XYZ_MEM(&tmp_, 0, s);                        \
        VU0_LQC2(4, t_, 0);                                     \
        VU0_SQC2_MEM(4, &(r), 0);                               \
    }

/* The same with the temporary read by address: retail reuses the first product's pointer
 * (0x1B11D8). With cVec.h's CVEC_INIT_MUL_S here, 332 for 330 instructions. */
#define TWOVOL_MUL(r, a, s)                                     \
    {                                                           \
        cVec *a_ = (a);                                         \
                                                                \
        VU0_LQC2(4, a_, 0);                                     \
        VU0_SQC2_MEM(4, &tmp_, 0);                              \
        VU0_VSCALE_XYZ_MEM(&tmp_, 0, s);                        \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &(r), 0);                               \
    }

/* *d += *a * s; (operator+=: this is bound before the argument is evaluated) */
#define TWOVOL_ADD_MUL(d, a, s)                                 \
    {                                                           \
        cVec *d_ = (d);                                         \
                                                                \
        CVEC_INIT_MUL(ret_, a, s);                              \
        CVEC_ADD_TO(*d_, &ret_);                                \
    }

#define TWOVOL_GRAVITY      0.026f
#define TWOVOL_STILL        0.000025f   /* squared ground speed below which it stops rolling */
#define TWOVOL_FLOOR_DROP   10.5f
#define TWOVOL_FLOOR_LIFT   0.2f
#define TWOVOL_REST_SPEED   0.104f
#define TWOVOL_BOUNCE_SE    0x118

/* Flight of a thrown two-volume object. While radius (the countdown) is above 0 and field600
 * is 0: count down by the speed rate, unless cEmManage_CkPlCatched is nonzero or slotWait is
 * above 0; add vel times the rate to the position and apply gravity to vel. While the squared
 * ground speed is above TWOVOL_STILL, add spin times the rate to rot (0x100); otherwise scale
 * rot by 1 - 0.1 * rate. A floor hit with the position under TWOVOL_FLOOR_LIFT above it puts it
 * there: below TWOVOL_REST_SPEED vertical speed vel is cleared, else it bounces, spin is damped
 * and the first bounce plays a sound. A second line, from the old position, reflects vel off
 * what it hits and damps spin. The position then goes to func_00292F70 and func_00291FE8.
 * Once the countdown is 0 or less: stop the sound, play sound 2 and effect 0x58, run
 * InitDamageCollPair_1B18B8 and KillEffect(self, 7, 2), and set mode 3. unk531 is set to 2 on
 * every call. */
__attribute__((section(".text.func_001B1070")))
void func_001B1070(cOmTwoVol *self)
{
    cVec old;
    cVec hit;
    cVec normal;
    cVec from;
    cVec to;
    CVEC_TEMPS;
    float mtx[4][4];
    float rate;

    self->base.unk531 = 2;
    rate = cEmManage_GetSpeedRate(&D_005864F0);
    if (self->radius > 0.0f && self->field600 == 0) {
        /* Retail loads the position pointer once for the copy into old and the add (0x1B1110,
         * 0x1B115C); with self->base.pos at both uses, 332 for 330 instructions. */
        cVec *pos;

        if (!cEmManage_CkPlCatched(&D_005864F0) && D_005864F0.slotWait <= 0) {
            self->radius -= rate;
        }
        pos = self->base.pos;
        CVEC_COPY(old, pos);
        CVEC_ZERO(hit);
        CVEC_ZERO(normal);
        CVEC_ZERO(from);
        CVEC_ZERO(to);
        TWOVOL_ADD_MUL(pos, &self->vel, rate);
        self->vel.y -= rate * TWOVOL_GRAVITY;
        if (self->vel.x * self->vel.x + self->vel.z * self->vel.z > TWOVOL_STILL) {
            TWOVOL_MUL(ret_, &self->spin, rate);
            CVEC_ADD_TO(self->base.rot, &ret_);
        } else {
            CVEC_MUL_SCALAR(self->base.rot, 1.0f - rate * 0.1f);
        }
        Adjust_theta_vec(&self->base.rot.x);

        cVec_copy3(&from, self->base.pos);
        cVec_copy3(&to, self->base.pos);
        from.y = old.y;
        to.y -= TWOVOL_FLOOR_DROP;
        if (ChkLine(&from, &to, &hit, &normal, 2, 0, 0, 0, 0, 0, 0, 0, 1) == 1
            && self->base.pos->y < hit.y + TWOVOL_FLOOR_LIFT) {
            self->base.pos->y = hit.y + TWOVOL_FLOOR_LIFT;
            if (absf(self->vel.y) < TWOVOL_REST_SPEED) {
                self->vel.x = 0.0f;
                self->vel.z = 0.0f;
                self->vel.y = 0.0f;
            } else {
                self->vel.x *= 0.4f;
                self->vel.z *= 0.4f;
                self->vel.y = self->vel.y * -0.5f;
                CVEC_MUL_SCALAR(self->spin, 0.8f);
                if (!self->bounced) {
                    self->bounced = 1;
                    /* cast: the object starts with cObj's fields */
                    cSnd_SeCall_2CBA48(&D_005FEE00, 0, TWOVOL_BOUNCE_SE, (struct cObj *)self,
                                       0, 0, 0, 0);
                }
            }
        }

        cVec_copy3(&from, &old);
        cVec_copy3(&to, self->base.pos);
        if (ChkLine(&from, &to, &hit, &normal, 1, 4, 0, 0, 0, 0, 0, 0, 1) == 1) {
            /* cast: func_001B19E0 takes the first three floats of the normal */
            func_001B19E0(self, mtx, (cObjSimpleVec3 *)&normal);
            cVec_applyMatrix(&self->vel, mtx);
            CVEC_MUL_SCALAR(self->spin, 0.8f);
        }
        func_00292F70(&D_005864F0, self->base.pos);
        func_00291FE8(&D_005864F0, self->base.pos, 2);
    }
    if (self->radius <= 0.0f) {
        cSnd_SeStop(&D_005FEE00, self->field668);
        self->field668 = 0;
        /* cast: as above */
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 2, (struct cObj *)self, 0, 0, 0, 0);
        SetEffectPos(0x58, 6, 0, self->base.pos, 1.0f, -1);
        /* cast: InitDamageCollPair_1B18B8 takes the object as bytes */
        InitDamageCollPair_1B18B8((unsigned char *)self);
        KillEffect(self, 7, 2);
        self->base.mode = 3;
    }
}
