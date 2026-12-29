/* sn-2.95.3-136 matched TU. */
#include "godhand/bitWord.h"
#include "godhand/CustomIDPanel.h"

/* Fades element 4 in, then pulses its alpha; nothing while flags bit 2 is clear. State 0 blends
 * the colour from 0 to 0x80 on all four channels over 15 frames, shows the element and sets the
 * timer to 15; state 1 counts it down to 0, then starts the alpha blending back and forth between
 * 0x80 and 0x4D (frames argument 5); state 2 leaves it running. Called by func_001F28F0
 * (0x1F291C). */
__attribute__((section(".text.func_001F32A0")))
void func_001F32A0(IdUi *self)
{
    if (!TestBit(&self->flags, 2)) {
        return;
    }
    switch (self->anim[2].state) {
    case 0:
        {
            /* The colours are built as bitfields and passed as their words, as
             * cCockGameOver_flashIntro passes them: retail masks each byte into a word it
             * hasn't loaded (0x1F32E0 to 0x1F3320). */
            CustomIDColor off, on;

            off.r = 0; off.g = 0; off.b = 0; off.a = 0;
            on.r = 0x80; on.g = 0x80; on.b = 0x80; on.a = 0x80;
            /* (unsigned int *): the bitfields' words */
            CustomIDWork_SetColorAnimNormal_2D68D8(&self->work[4],
                                                   COL_FROM_WORD(*(unsigned int *)&off),
                                                   COL_FROM_WORD(*(unsigned int *)&on), 0xF);
        }
        SetCustomIDDispOneOrAll_1F29C0(self, 4, 1);
        self->anim[2].timer = 15;
        self->anim[2].state++;
        break;
    case 1:
        if (self->anim[2].timer == 0) {
            CustomIDColor from, to;

            from.r = 0x80; from.g = 0x80; from.b = 0x80; from.a = 0x80;
            to.r = 0x80; to.g = 0x80; to.b = 0x80; to.a = 0x4D;
            /* (unsigned int *): the bitfields' words, as above */
            CustomIDWork_SetColorAnimSin(&self->work[4], COL_FROM_WORD(*(unsigned int *)&from),
                                         COL_FROM_WORD(*(unsigned int *)&to), 5);
            self->anim[2].state++;
        } else {
            self->anim[2].timer--;
        }
        break;
    /* Retail tests for 1, then < 2, then 0 (0x1F32C8 to 0x1F32D8), which takes a third case
     * above 1. That it is 2, the state state 1 goes to, is our guess. */
    case 2:
        break;
    }
}

