/* sn-2.95.3-136 matched TU. */
#include "godhand/bitWord.h"
#include "godhand/CustomIDPanel.h"

/* Second animation of the coliseum battle's id screen, while flags bit 1 is set: fade element 2
 * in over 15 frames, then pulse its colour. State 2 leaves it running; that the third case is 2
 * is our guess. */
__attribute__((section(".text.func_001F3118")))
void func_001F3118(IdUi *self)
{
    CustomIDColor col;
    CustomIDColor from;
    CustomIDColor to;

    if (!TestBit(&self->flags, 1))
        return;
    switch (self->anim[1].state) {
    case 0:
        {
            CustomIDColor zero;

            zero.r = 0;
            zero.g = 0;
            zero.b = 0;
            zero.a = 0;
            col.r = 0x73;
            col.g = 0x73;
            col.b = 0x73;
            col.a = 0x80;
            CustomIDWork_SetColorAnimNormal_2D68D8(&self->work[2],
                                                   COL_FROM_WORD(*(unsigned int *)&zero),
                                                   COL_FROM_WORD(*(unsigned int *)&col), 15);
        }
        SetCustomIDDispOneOrAll_1F29C0(self, 2, 1);
        self->anim[1].timer = 15;
        self->anim[1].state++;
        break;
    case 1:
        if (self->anim[1].timer == 0) {
            from.r = 0x73;
            from.g = 0x73;
            from.b = 0x73;
            from.a = 0x80;
            to.r = 0xA8;
            to.g = 0xA8;
            to.b = 0xA8;
            to.a = 0x80;
            CustomIDWork_SetColorAnimSin(&self->work[2], COL_FROM_WORD(*(unsigned int *)&from),
                                         COL_FROM_WORD(*(unsigned int *)&to), 3);
            self->anim[1].state++;
        } else {
            self->anim[1].timer--;
        }
        break;
    case 2:
        break;
    }
}

