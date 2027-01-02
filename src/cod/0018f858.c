/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cEmManage.h"
#include "godhand/effectPos.h"
#include "godhand/cSnd.h"
#include "godhand/mtx.h"
#include "godhand/objField.h"
#include "godhand/vu0.h"
#include "godhand/angle.h"
#include "godhand/cOmBaseRetire.h"


typedef struct cOmBreakSlide {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x70];
    short timer;                        /* 0x650 */
    char unk652[6];
    cDamageUnit *bodyHit;               /* 0x658 */
    char unk65C[4];
    cVec slideVel;                      /* 0x660 */
    char unk670[0x10];
    cOmBreakDebris debris[7];           /* 0x680..0x920 */
} cOmBreakSlide;                        /* 0x920 */

extern void func_0018FE60(char *p);

/* Breakable sliding object phase machine (phases 0..5) and debris update (parts
 * 1..6): spawn break effect and sound, scatter parts, flash bodyHit (phase 0),
 * advance to phase 2 (phase 1), wait 45 frames (phase 2), fade tint.w over 15
 * frames (phase 3), enter mode 3 (phase 4), or slide and damp slideVel before
 * restoring hp to hpMax (phase 5); step active debris. */
__attribute__((section(".text.func_0018F858")))
void func_0018F858(cOmBreakSlide *self)
{
    int i;

    switch (self->base.phase) {
    case 0: {
        cVec pos __attribute__((aligned(16)));
        cVec *p;

        VU0_SQC2_VF0_MEM(&pos, 0);
        p = CVCALL_FN(&self->base, 16, cVec *(*)(void *))(CVCALL_THIS(&self->base, 16));
        /* the inlined operator= self check; if (1) is 11 words off */
        if (&pos != p) {
            pos.x = p->x;
            pos.y = p->y;
            pos.z = p->z;
        }
        SetEffectPos(0, 0x12, 0, &pos, 1.0f, -1);
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 2, (cObj *)self, 0, 0, 0, 0);
        func_0018FE60((char *)self);
        if (self->bodyHit != 0) {
            cDamageUnit_SetDamageCollFlashActive(self->bodyHit, 1, 2);
        }
        SetField5B0Bit2ClearBit8_1B7908(&self->base);
        self->timer = 45;
        self->base.phase = 1;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    }
    case 1:
        self->base.phase = 2;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    case 2:
        if (--self->timer <= 0) {
            self->timer = 15;
            self->base.phase = 3;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    case 3:
        self->timer--;
        self->base.tint.w = (float)self->timer / 15.0f;
        if (self->timer <= 0) {
            self->base.phase = 4;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    case 4:
        self->base.mode = 3;
        self->base.phase = 0;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    case 5:
        VU0_VADD_XYZ_IP(self->base.pos, 0, &self->slideVel);
        VU0_VSCALE_XYZ_MEM(&self->slideVel, 0, 0.9f);
        if (--self->timer <= 0) {
            self->base.mode = 0;
            self->base.hp = self->base.hpMax;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    }

    for (i = 1; i < 7 && self->base.partNum != i; i++) {
        cOmBreakDebris_update(&self->debris[i], -1000.0f);
    }
}
