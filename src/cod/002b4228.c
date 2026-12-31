/* sn-2.95.3-136 matched TU. */
#include "godhand/cMessage.h"

/* Advance one frame of the closing ease, EaseStep_advance's run backwards: easeIn = t*t and the
 * frame size is 2t - t*t, with t = frames left / 6. Returns 1 on the last frame. */
__attribute__((section(".text.func_002B4228")))
int func_002B4228(cMessageWin *self)
{
    unsigned int left;  /* unsigned: retail converts it with the unsigned sequence (0x2B4238) */
    float t;
    float easeOut;

    self->frame++;
    left = EASE_STEP_FRAMES - self->frame;
    t = left / 6.0f;
    self->easeIn = (left * left) / 36.0f;
    easeOut = 2.0f * t - self->easeIn;
    self->frameW = easeOut;
    self->frameH = easeOut;
    return self->frame == EASE_STEP_FRAMES;
}
