/* sn-2.95.3-136 matched TU. */
/* C++: plain C is 28 words off. */
extern "C" {
#include "godhand/cEm00.h"
#include "godhand/cObjBase.h"
#include "godhand/cCoreSave.h"
#include "godhand/cIDBase.h"
#include "godhand/DispMgr.h"
#include "godhand/gameWork.h"
#include "godhand/cGameObj.h"
#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/capVu0.h"
#include "godhand/vu0.h"

/* Place the HUD bar over the enemy, ease barPos toward that point, and draw it. */
__attribute__((section(".text.func_0028EDD0")))
void func_0028EDD0(cEm00 *self)
{
    unsigned long sys;
    cVec pos;
    cVec t;
    float len;

    /* (cObjBase *): KageDraw takes the actor base. */
    cObjBase_KageDraw((cObjBase *)self);
    sys = GAME_FLAGS_FROM_24.flags;
    /* == 1: retail tests the bit with dsrl and andi (0x28EDF4). */
    if (((sys >> 3) & 1) == 1) {
        return;
    }
    if (GAME_FLAGS_FROM_24.flags5E0 & 0x40000) {
        return;
    }
    if (cCoreSave_getStateBit0(&D_00569B70) != 0) {
        return;
    }
    if (self->unk615 != 0) {
        return;
    }
    if (self->active != 0) {
        return;
    }
    if (self->hpMax == 0) {
        return;
    }

    /* x and z from the enemy, y from child 4. */
    CVEC_ZERO(pos);
    cVec_set4(&t, self->mtx[12], self->mtx[13], self->mtx[14], 1.0f);
    pos.x = t.x;
    {
        /* The count's slot is reused by the step vector (0x28EE90, 0x28F040).
         * With one int, 204 for 205 instructions. */
        int frame[4];
        /* (cGameObj *): childAt takes the game object. */
        cParts *child = cGameObj_childAt((cGameObj *)self, frame, 4);

        cVec_set4(&t, child->mtx[12], child->mtx[13], child->mtx[14], 1.0f);
        pos.y = t.y;
    }
    cVec step;
    cVec tmp;

    cVec_set4(&t, self->mtx[12], self->mtx[13], self->mtx[14], 1.0f);
    pos.z = t.z;

    if ((self->unk62C & 1) == 0) {
        switch (self->emNo) {
        case 0x223:
            self->barAnim = &Cockpit->emBar.part[0].base;
            break;
        case 0x209:
            self->barAnim = &Cockpit->emBar.part[1].base;
            break;
        case 0x220:
        case 0x221:
        case 0x222:
            self->barAnim = &Cockpit->emBar.base;
            break;
        }
        cIDBase_restartAnim(self->barAnim);
        cVec_copy3(&self->barPos, &pos);
        self->unk62C |= 1;
    }

    VU0_ZERO_VSUB_XYZ_MEM(&tmp, 0, &pos, &self->barPos);
    VU0_LQC2(4, &tmp, 0);
    VU0_SQC2_MEM(4, &t, 0);
    len = capVu0Length(&t.x);
    if (!(self->unk62C & 2) && len > 0.1f) {
        self->unk62C |= 2;
    }
    {
        /* Held and tested: retail loads unk62C once (0x28EFE4). Without it, 206 for 205. */
        unsigned short ease = self->unk62C;

        if (ease & 2) {
            cVec diff;
            cVec tmp2;
            /* &diff is formed before the subtract (0x28EFF0). Without it, 206 for 205. */
            cVec *r_ = &diff;

            VU0_ZERO_VSUB_XYZ_MEM(&tmp2, 0, &pos, &self->barPos);
            VU0_LQC2(4, &tmp2, 0);
            VU0_SQC2_MEM(4, r_, 0);
            {
                /* 0.3 held across the scale (0x28F014). Without it, 5 words differ. */
                float s_ = 0.3f;

                VU0_LQC2(4, &diff, 0);
                VU0_SQC2_MEM(4, &tmp2, 0);
                VU0_VSCALE_XYZ_MEM(&tmp2, 0, s_);
                VU0_LQC2(4, &tmp2, 0);
                VU0_SQC2_MEM(4, &step, 0);
            }
            {
                /* Both addresses bound before the add (0x28F044, 0x28F048).
                 * Without them, 3 words differ. */
                cVec *a_ = &self->barPos;
                cVec *b_ = &step;

                VU0_LQC2(4, a_, 0);
                VU0_SQC2_MEM(4, &tmp2, 0);
                VU0_VADD_XYZ_IP(&tmp2, 0, b_);
                VU0_LQC2(4, &tmp2, 0);
                VU0_SQC2_MEM(4, &t, 0);
            }
            cVec_copy3(&self->barPos, &t);
            if (len < 0.0001f) {
                self->unk62C &= ~2;
            }
        }
    }

    if (self->unk614 != 0) {
        CVEC_COPY(t, &self->barPos);
        func_0028F5B0(self, &t);
    } else {
        CVEC_COPY(t, &self->barPos);
        func_0028F108(self, &t);
    }
}

}
