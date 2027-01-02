/* sn-2.95.3-136 matched TU. */
/* C++: as C, 67 words differ (of 280). */
extern "C" {

#include "godhand/cOmThrow.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cEmManage.h"
#include "godhand/cModel.h"
#include "godhand/capVu0.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/fpu.h"
#include "godhand/sceVu0.h"
#include "godhand/player.h"
#include "godhand/pl00.h"

/* Step 0 faces the object along vel, gives it 90 frames of life and 10 without gravity. Step 1
 * spins child 0 and moves by vel. A line hit puts it 0.3 back from the hit along -vel and ends
 * the throw. Otherwise the hit volume is armed (kind 0x30, 80 times the player's power, for
 * actor 0x310, else kind 0x36, 30 times it), a volume that had struck something shortens the
 * life to 2, and the throw ends when life runs out. */
__attribute__((section(".text.func_001C8288")))
void func_001C8288(cOmThrow *self)
{
    /* Getplayer returns a cGameObj * (player.h); retail reads pl00's power (0x1C863C) */
    pl00 *pl = (pl00 *)Getplayer();
    float rate = cEmManage_GetSpeedRate(&D_005864F0);
    cVec to;
    cVec from;
    cVec hit;
    cParts *child;
    int struck;

    CVEC_ZERO(to);
    CVEC_COPY(from, self->base.pos);
    CVEC_ZERO(hit);
    {
        int frame[4];   /* cOmBase_childAt's dead store (sw at 0x1C82E8) */

        child = cOmBase_childAt(&self->base, frame, 0);
    }
    struck = 0;
    if (self->give != 0)
        struck = self->give->attacker != 0;
    switch (self->base.step) {
    case 0:
        {
            float len;
            float sq = self->vel.x * self->vel.x + self->vel.z * self->vel.z;

            /* the bare sqrt.s, without __builtin_sqrtf's NaN check */
            FPU_SQRT_S(len, sq);
            self->base.rot.x = -capVu0Atan2(self->vel.y, len);
        }
        self->base.rot.y = capVu0Atan2(self->vel.x, self->vel.z);
        self->life = 90.0f;
        self->unk628 = 10.0f;
        self->base.step++;
        self->base.rot.z = 0.0f;
        /* fall through */
    case 1:
        {
            cVec dir;
            cVec ret_;
            cVec tmp_;
            cVec back;

            if (child != 0)
                child->rot.x += rate * 0.87266463f;
            CVEC_INIT_MUL_S_LATE(ret_, &self->vel, rate);
            CVEC_ADD_TO(*self->base.pos, &ret_);
            if (self->unk628 > 0.0f)
                self->unk628 -= rate;
            else
                self->vel.y -= rate * 0.013f;
            cVec_copy3(&to, self->base.pos);
            if (ChkLine(&from, &to, &hit, 0, 7, 0x534, 0, 0, 0, 0, 0, 0, 1) != 0) {
                CVEC_ZERO(dir);
                CVEC_INIT_MUL_S_BOUND(ret_, back, &self->vel, -1.0f);
                cVec_copy3(&dir, &ret_);
                cVec_unitOf(&tmp_, &dir);
                CVEC_COPY(ret_, &tmp_);
                cVec_copy3(&dir, &ret_);
                {
                    cVec *d = &dir;     /* bound before the scale, as in 001cba28.c; with &dir
                                         * by name, 15 words differ (of 280) */

                    CVEC_MUL_SCALAR(dir, 0.3f);
                    CVEC_ADD(&hit, d);
                }
                CVEC_PUT(self->base.pos, ret_);
                func_001C8DD8(self);
            } else {
                /* (cDamageUnit *): the give starts with cDamageUnit's fields (cDamageGive.h) */
                cDamageUnit_SetDamageCollRadius((cDamageUnit *)self->give, self->sphereId, 1.0f);
                cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give, 1);
                /* Power is written in each branch, which is our guess: retail has one store,
                 * after they merge (0x1C864C). With one statement after them, 16 words differ
                 * (of 280). */
                if (self->base.actorId != 0x310) {
                    self->give->kind = 0x36;
                    self->give->power = pl->power * 30.0f;
                } else {
                    self->give->kind = 0x30;
                    self->give->power = pl->power * 80.0f;
                }
                cDamageGive_setParams(self->give, 0, -1);
                cDamageGive_SetDmgGiveHitVec(self->give, &self->vel);
                if (struck) {
                    if (self->life > 2.0f)
                        self->life = 2.0f;
                }
                self->life -= rate;
                if (self->life <= 0.0f)
                    func_001C8DD8(self);
                LineObjB_checkWaterHit(self);
            }
        }
        break;
    }
}

}
