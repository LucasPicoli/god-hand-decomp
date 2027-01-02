/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cOmHitVolume.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cEmManage.h"
#include "godhand/mtx.h"
#include "godhand/objField.h"
#include "godhand/vu0.h"
#include "godhand/angle.h"
#include "godhand/cOmBaseRetire.h"

typedef struct cOmBreakDyn {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x24];
    cDamageUnit *bodyHit;               /* 0x604 */
    cOmBreakDebris *debris;             /* 0x608 */
    signed char debrisCount;            /* 0x60C */
    char unk60D;
    short timer;                        /* 0x60E */
} cOmBreakDyn;

/* Breakable object phase machine (phases 0..3) and dynamic debris update: call
 * vtable break hooks 22 and 24, scatter parts, flash bodyHit, wait 30 frames
 * (phase 1), fade tint.w over 15 frames (phase 2), enter mode 3 (phase 3), and
 * step active debris. */
__attribute__((section(".text.func_001C2DA0")))
void func_001C2DA0(cOmBreakDyn *self)
{
    int i;

    switch (self->base.phase) {
    case 0:
        CVCALL_FN(&self->base, 22, void (*)(void *))(CVCALL_THIS(&self->base, 22));
        CVCALL_FN(&self->base, 24, void (*)(void *))(CVCALL_THIS(&self->base, 24));
        func_001C3540((cOmHitVolume *)self);
        SetField5B0Bit2ClearBit8_1B7908(&self->base);
        if (self->bodyHit != 0) {
            cDamageUnit_SetDamageCollFlashActive(self->bodyHit, 1, 4);
        }
        self->base.phase = 1;
        self->timer = 30;
        self->base.step = 0;
        self->base.stepArg = 0;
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

    for (i = 0; i < self->debrisCount && i < self->base.partNum; i++) {
        cOmBreakDebris_updateByRec(&self->debris[i], -1000.0f);
    }
}
