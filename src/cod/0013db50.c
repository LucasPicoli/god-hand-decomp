/* sn-2.95.3-136 matched TU. */
#include "godhand/CustomIDPanel.h"
#include "godhand/cCockGameOver.h"

/* One step of the intro flash; the steps are listed at the prototype in cCockGameOver.h. */
__attribute__((section(".text.cCockGameOver_flashIntro")))
void cCockGameOver_flashIntro(cCockGameOver *self)
{
    switch (self->flashStep) {
    case 0:
        self->flashTimer = 8;
        self->flashStep++;
        break;
    case 1:
        if (self->flashTimer == 0) {
            CustomIDColor col;

            col.r = 0x80; col.g = 0x80; col.b = 0x80; col.a = 0x80;
            /* the bitfield colours go as their words, as main's panels pass them */
            CustomIDWork_SetColorAnimNormal_2D6898(&self->cw[4],
                                                   COL_FROM_WORD(*(unsigned int *)&col), 1);
            CustomIDWork_SetDisp(&self->cw[4], 1);
            self->flashStep++;
        } else {
            self->flashTimer--;
        }
        break;
    case 2:
        self->flashTimer = 0x14;
        CustomIDWork_SetDisp(&self->cw[0], 1);
        CustomIDWork_SetDisp(&self->cw[2], 1);
        func_002D69A8(&self->cw[2], 1.0f, 0.0f, self->flashTimer);
        self->flashStep++;
        break;
    case 3:
        if (self->flashTimer == 0) {
            CustomIDColor from, to, off, on;

            from.r = 0x80; from.g = 0x80; from.b = 0x80; from.a = 0x80;
            to.r = 0xD0; to.g = 0xD0; to.b = 0xD0; to.a = 0;
            /* the bitfield colours go as their words, as main's panels pass them */
            CustomIDWork_SetColorAnimNormal_2D68D8(&self->cw[4],
                                                   COL_FROM_WORD(*(unsigned int *)&from),
                                                   COL_FROM_WORD(*(unsigned int *)&to), 0xF);
            CustomIDWork_SetDisp(&self->cw[1], 1);
            off.r = 0; off.g = 0; off.b = 0; off.a = 0;
            on.r = 0x80; on.g = 0x80; on.b = 0x80; on.a = 0x80;
            /* the bitfield colours go as their words, as main's panels pass them */
            CustomIDWork_SetColorAnimNormal_2D68D8(&self->cw[1],
                                                   COL_FROM_WORD(*(unsigned int *)&off),
                                                   COL_FROM_WORD(*(unsigned int *)&on), 6);
            self->flashTimer = 6;
            self->flashStep++;
        } else {
            self->flashTimer--;
        }
        break;
    case 4:
        if (self->flashTimer == 0) {
            CustomIDColor from, to;

            from.r = 0x80; from.g = 0x80; from.b = 0x80; from.a = 0x80;
            to.r = 0xD0; to.g = 0xD0; to.b = 0xD0; to.a = 0x80;
            /* the bitfield colours go as their words, as main's panels pass them */
            CustomIDWork_SetColorAnimSin(&self->cw[1], COL_FROM_WORD(*(unsigned int *)&from),
                                         COL_FROM_WORD(*(unsigned int *)&to), 6);
            self->flashStep++;
        } else {
            self->flashTimer--;
        }
        break;
    case 5:
        if (self->step == 2) {
            self->flashStep++;
        }
        break;
    case 6: {
        CustomIDColor from, to;

        CustomIDWork_SetDisp(&self->cw[3], 1);
        from.r = 0x80; from.g = 0x80; from.b = 0x80; from.a = 0;
        to.r = 0x80; to.g = 0x80; to.b = 0x80; to.a = 0x80;
        /* the bitfield colours go as their words, as main's panels pass them */
        CustomIDWork_SetColorAnimNormal_2D68D8(&self->cw[3], COL_FROM_WORD(*(unsigned int *)&from),
                                               COL_FROM_WORD(*(unsigned int *)&to), 0x1E);
        self->flashStep++;
        break;
    }
    case 7:
        break;
    }
}
