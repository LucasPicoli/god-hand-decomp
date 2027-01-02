/* sn-2.95.3-136 matched TU. */
extern "C" {

/* SN C++ (the 001abe80.cc form): sibling blocks share stack slots as
 * retail's do, and the range test takes const int &. As plain C with a
 * by-value test: 52 words off. */

#include "godhand/cOmBase.h"
#include "godhand/cOmBreak.h"
#include "godhand/cEmManage.h"
#include "godhand/cSnd.h"
#include "godhand/mtx.h"
#include "godhand/objField.h"
#include "godhand/vu0.h"
#include "godhand/angle.h"
#include "godhand/cCollisionScroll.h"
#include "godhand/cOmBaseRetire.h"

/* long f2 from an unsigned read: int f2 = self->flags2 is 2 words off. */
static __inline__ long omBase_flag2Bit(cOmBase *self, int bit)
{
    long f2 = (unsigned int)self->flags2;

    return (f2 >> bit) & 1;
}

/* cOmPartsBox break phase machine (phases 0..3) and debris update (parts
 * 1..partCount-1): spawn break effect 0/0x1A and sound, scatter parts,
 * release stage collision, wait 30 frames (phase 1), fade tint.w over 15
 * frames (phase 2), enter mode 3 (phase 3), and step active debris. */
__attribute__((section(".text.func_001BC748")))
void func_001BC748(cOmPartsBox *self)
{
    int i;

    switch (self->base.phase) {
    case 0: {
        cEffectParam param __attribute__((aligned(16)));
        cVec pos __attribute__((aligned(16)));
        cVec *p;

        cEffectParam_init(&param);
        param.unk70 = 0;
        param.unk72 = 0;
        param.unk74 = 0;
        param.unk78 = 0;
        if (omBase_flag2Bit(&self->base, 5)) {
            param.flags = 2;
        }
        VU0_SQC2_VF0_MEM(&pos, 0);
        p = CVCALL_FN(&self->base, 16, cVec *(*)(void *))(CVCALL_THIS(&self->base, 16));
        /* the inlined operator= self check; if (1) is 11 words off */
        if (&pos != p) {
            pos.x = p->x;
            pos.y = p->y;
            pos.z = p->z;
        }
        SetEffect(0, 0x1A, (cObj *)self, &param, -1, EFFECT_FOLLOW_OWNER);
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0, (cObj *)self, 0, 0, 0, 0);
        cOmPartsBox_placeParts(self);
        SetField5B0Bit2ClearBit8_1B7908(&self->base);
        if (self->coll != 0) {
            /* (cCollisionScrollSolid *): coll (void * in cOmBreak.h) is the body being released */
            func_0012EC58(&D_005CAE50, (cCollisionScrollSolid *)self->coll);
            self->coll = 0;
        }
        self->base.phase = 1;
        self->timer = 30;
        self->base.step = 0;
        self->base.stepArg = 0;
    }
        /* fallthrough */
    case 1:
        if (--self->timer <= 0) {
            self->timer = 15;
            self->base.phase = 2;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    case 2:
        self->timer--;
        self->base.tint.w = (float)self->timer / 15.0f;
        if (self->timer <= 0) {
            self->base.phase = 3;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    case 3:
        self->base.mode = 3;
        self->base.phase = 0;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    }

    for (i = 1; i < self->partCount && self->base.partNum != i; i++) {
        cOmBreakDebris_updateByRec(&self->debris[i], -1000.0f);
    }
}

}
