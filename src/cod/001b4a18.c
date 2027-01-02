/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cEmManage.h"
#include "godhand/cSnd.h"
#include "godhand/mtx.h"
#include "godhand/objField.h"
#include "godhand/vu0.h"
#include "godhand/angle.h"
#include "godhand/cOmBaseRetire.h"

typedef struct cOmPathBlade {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x68];
    int se;                             /* 0x648 */
    char unk64C[4];
    cDamageUnit *hit0;                  /* 0x650 */
    cDamageUnit *hit1;                  /* 0x654 */
    cDamageUnit *hit2;                  /* 0x658 */
    char unk65C[4];
    cOmBreakDebris debris[8];           /* 0x660..0x960 */
    short timer;                        /* 0x960 */
} cOmPathBlade;

extern void func_001B4F48(char *p);

/* Spinning-blade break phase machine (phases 0..3) and debris update (parts
 * 1..7): disable all three damage units, stop the blade SE, scatter parts,
 * wait 30 frames (phase 1), fade tint.w over 15 frames (phase 2), enter
 * mode 4 (phase 3), and step active debris. */
__attribute__((section(".text.func_001B4A18")))
void func_001B4A18(cOmPathBlade *self)
{
    int i;

    switch (self->base.phase) {
    case 0:
        if (self->hit0 != 0) {
            cDamageUnit_SetDamageCollActive(self->hit0, 0);
        }
        if (self->hit1 != 0) {
            cDamageUnit_SetDamageCollActive(self->hit1, 0);
        }
        if (self->hit2 != 0) {
            cDamageUnit_SetDamageCollActive(self->hit2, 0);
        }
        cSnd_SeStop(&D_005FEE00, self->se);
        self->se = 0;
        func_001B4F48((char *)self);
        SetField5B0Bit2ClearBit8_1B7908(&self->base);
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
        self->base.mode = 4;
        self->base.phase = 0;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    }

    for (i = 1; i < 8 && self->base.partNum != i; i++) {
        cOmBreakDebris_update(&self->debris[i], -1000.0f);
    }
}
