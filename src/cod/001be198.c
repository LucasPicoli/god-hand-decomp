/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cEmManage.h"
#include "godhand/cSnd.h"
#include "godhand/mtx.h"
#include "godhand/objField.h"
#include "godhand/vu0.h"
#include "godhand/angle.h"
#include "godhand/cOmBaseRetire.h"

typedef struct cOmBreakEight {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x20];
    cOmBreakDebris debris[8];           /* 0x600..0x900 */
    int timer;                          /* 0x900 */
} cOmBreakEight;

extern void func_001BE740(char *p);

/* Breakable object phase machine (phases 0..3) and debris update (parts 1..7):
 * play break sound and effect 0x241/1, scatter parts, wait 30 frames (phase 1),
 * fade tint.w over 15 frames (phase 2), enter mode 3 (phase 3), and step active
 * debris. */
__attribute__((section(".text.func_001BE198")))
void func_001BE198(cOmBreakEight *self)
{
    int i;

    switch (self->base.phase) {
    case 0:
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 9, (cObj *)self, 0, 0, 0, 0);
        func_001BE740((char *)self);
        SetField5B0Bit2ClearBit8_1B7908(&self->base);
        self->timer = 30;
        SetEffect(0x241, 1, (cObj *)self, 0, -1, EFFECT_FOLLOW_OWNER);
        self->base.phase = 1;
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

    for (i = 1; i < 8 && self->base.partNum != i; i++) {
        cOmBreakDebris_update(&self->debris[i], -1000.0f);
    }
}
