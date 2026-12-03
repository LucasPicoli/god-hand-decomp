/* sn-2.95.3-136 matched TU. */
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/capVu0.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cOmBase.h"
#include "godhand/cModel.h"
#include "godhand/cEmManage.h"

/* The thrown object these phases run (phase table D_003BDE50); no header type
 * yet. It is a cOmBase: func_001C8DD8 releases its give at 0x600, then ends it
 * through cOmBase_dieCommon when the byte at 0x640 is set and calls its method
 * 20 otherwise. */
typedef struct ThrownObj {
    cOmBase base;
    char unk5E0[0x610 - 0x5E0];
    cVec vel;                           /* 0x610 */
    float life;                         /* 0x620 frames left in flight */
} ThrownObj;

typedef struct LineObjB LineObjB;

/* Defined on char * in 001b7de8.c; the (char *) casts go when that definition is typed. */
extern void func_001C8DD8(char *a0);
/* Defined on 0017d488.c's own LineObjB view; the (LineObjB *) cast goes when that record is typed. */
extern void LineObjB_checkWaterHit(LineObjB *self);

/* Flight phase. Step 0 faces the object along vel and gives it 90 frames. Step
 * 1 spins child 0, moves by vel and falls; on a hit it sits 0.3 above the hit
 * point and is handed to func_001C8DD8 (release its give, then die or call
 * method 20). Otherwise it counts its life down, is handed over the same way
 * at 0 and checks for water, on that last frame too. Other steps do nothing. */
__attribute__((section(".text.func_001C86E8")))
void func_001C86E8(ThrownObj *self)
{
    cVec to;
    cVec from;
    cVec hit;
    int frame[3]; /* 12 bytes at sp+0x60 for cOmBase_childAt's dead store (sw at 0x1C872C) */
    cVec step;
    cVec scaled;
    float rate;
    cOmBase *spin;

    rate = cEmManage_GetSpeedRate(&D_005864F0);
    CVEC_ZERO(to);
    CVEC_COPY(from, self->base.pos);
    CVEC_ZERO(hit);
    spin = cOmBase_childAt(&self->base, frame, 0);

    switch (self->base.step) {
    case 0:
        {
            float len;

            /* __builtin_sqrtf is a sqrtf call behind a NaN check here, 14 words off */
            FPU_SQRT_S(len, self->vel.x * self->vel.x + self->vel.z * self->vel.z);
            self->base.rot.x = -capVu0Atan2(self->vel.y, len);
        }
        self->base.rot.y = capVu0Atan2(self->vel.x, self->vel.z);
        self->life = 90.0f;
        self->base.step++;
        self->base.rot.z = 0.0f;
        /* fall through */
    case 1:
        if (spin != 0)
            spin->rot.x += rate * 0.87266463f;
        {
            cVec *pScaled = &scaled; /* bound before the copies, where retail takes the address; &scaled there is 4 words off */
            /* raw VU0 steps: CVEC_COPY/CVEC_MUL_SCALAR/CVEC_ADD_TO as in func_001CA238 is 2 words off */
            VU0_LQC2_SQC2_MEM(4, &scaled, &self->vel);
            VU0_VSCALE_XYZ_MEM(&scaled, 0, rate);
            VU0_LQC2_SQC2_MEM(4, &step, pScaled);
            VU0_VADD_XYZ_IP(self->base.pos, 0, &step);
        }
        self->vel.y -= rate * 0.013f;
        cVec_copy3(&to, self->base.pos);
        if (ChkLine(&from, &to, &hit, 0, 7, 0x534, 0, 0, 0, 0, 0, 0, 1) != 0) {
            cVec_copy3(self->base.pos, &hit);
            self->base.pos->y += 0.3f;
            func_001C8DD8((char *)self);
        } else {
            self->life -= rate;
            if (self->life <= 0.0f)
                func_001C8DD8((char *)self);
            LineObjB_checkWaterHit((LineObjB *)self);
        }
        break;
    }
}
