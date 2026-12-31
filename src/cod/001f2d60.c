/* sn-2.95.3-136 matched TU. */
#include "godhand/bitWord.h"
#include "godhand/cSnd.h"
#include "godhand/CustomIDPanel.h"
#include "godhand/cCamManager.h"
#include "godhand/cCamera.h"

#define CIDPANEL_ANIM0      0x01

/* First animation of the coliseum battle's id screen, while flags bit 0 is set: fade elements 0
 * and 1 in, pulse element 1 after 15 frames, then 30 frames later scale both up and fade them out
 * with a sound, hide elements 0, 1, 0xB and 0xC and clear the bit. */
__attribute__((section(".text.func_001F2D60")))
void func_001F2D60(IdUi *self)
{
    CustomIDColor c0;
    CustomIDColor c1;
    CustomIDColor from;
    CustomIDColor to;
    CustomIDColor white;

    if (!TestBit(&self->flags, 0))
        return;
    switch (self->anim[0].state) {
    case 0:
        self->anim[0].timer = 15;
        c0.r = 0x80;
        c0.g = 0x80;
        c0.b = 0x80;
        c0.a = 0;
        c1.r = 0x80;
        c1.g = 0x80;
        c1.b = 0x80;
        c1.a = 0x80;
        CustomIDWork_SetColorAnimNormal_2D68D8(&self->work[0],
                                               COL_FROM_WORD(*(unsigned int *)&c0),
                                               COL_FROM_WORD(*(unsigned int *)&c1),
                                               self->anim[0].timer);
        SetCustomIDDispOneOrAll_1F29C0(self, 0, 1);
        c0.r = 0x80;
        c0.g = 0x80;
        c0.b = 0x80;
        c0.a = 0;
        c1.r = 0xD0;
        c1.g = 0xD0;
        c1.b = 0xD0;
        c1.a = 0x80;
        CustomIDWork_SetColorAnimNormal_2D68D8(&self->work[1],
                                               COL_FROM_WORD(*(unsigned int *)&c0),
                                               COL_FROM_WORD(*(unsigned int *)&c1),
                                               self->anim[0].timer);
        SetCustomIDDispOneOrAll_1F29C0(self, 1, 1);
        self->anim[0].state++;
        break;
    case 1:
        if (self->anim[0].timer == 0) {
            from.r = 0xD0;
            from.g = 0xD0;
            from.b = 0xD0;
            from.a = 0x80;
            to.r = 0x50;
            to.g = 0x50;
            to.b = 0x50;
            to.a = 0x80;
            self->anim[0].timer = 30;
            CustomIDWork_SetColorAnimSin(&self->work[1], COL_FROM_WORD(*(unsigned int *)&from),
                                         COL_FROM_WORD(*(unsigned int *)&to), 6);
            self->anim[0].state++;
        } else {
            self->anim[0].timer--;
        }
        break;
    case 2:
        if (self->anim[0].timer == 0) {
            white.r = 0xFF;
            white.g = 0xFF;
            white.b = 0xFF;
            white.a = 0;
            CustomIDWork_SetColorAnimNormal_2D6898(&self->work[0],
                                                   COL_FROM_WORD(*(unsigned int *)&white), 10);
            CustomIDWork_ResetColorAnim(&self->work[1]);
            CustomIDWork_SetColorAnimNormal_2D6898(&self->work[1],
                                                   COL_FROM_WORD(*(unsigned int *)&white), 10);
            CustomIDWork_SetScaleAnimNormal(&self->work[0], 1.0f, 2.5f, 10);
            CustomIDWork_SetScaleAnimNormal(&self->work[1], 1.0f, 2.0f, 10);
            cSnd_SeCall(&D_005FEE00, 2, 0x105, &D_005CAFF0[0]->eye.x, 0, 0);
            self->anim[0].timer = 10;
            self->anim[0].state++;
        } else {
            self->anim[0].timer--;
        }
        break;
    case 3:
        if (self->anim[0].timer == 0) {
            SetCustomIDDispOneOrAll_1F29C0(self, 0, 0);
            SetCustomIDDispOneOrAll_1F29C0(self, 1, 0);
            SetCustomIDDispOneOrAll_1F29C0(self, 0xB, 0);
            SetCustomIDDispOneOrAll_1F29C0(self, 0xC, 0);
            self->anim[0].state = 0;
            self->anim[0].timer = 0;
            self->flags &= ~CIDPANEL_ANIM0;
        } else {
            self->anim[0].timer--;
        }
        break;
    }
}

