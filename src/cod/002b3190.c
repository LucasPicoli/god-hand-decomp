/* sn-2.95.3-136 matched TU. */

#include "godhand/cMessage.h"

/* A six-frame ease step on a message window: its frame counter and the frame size it drives. */
#define EASE_STEP_FRAMES 6

/* Advance one frame: easeIn = t*t, easeOut = 2t - t*t with t = frame / 6;
   easeOut goes to frameW and frameH.
   Returns 1 on the last frame. */
__attribute__((section(".text.EaseStep_advance")))
int EaseStep_advance(cMessageWin *self) {
    int frame;
    float easeOut;
    frame = self->frame + 1;
    self->frame = frame;
    self->easeIn = (float)(frame * frame) / 36.0f;
    easeOut = (float)frame / 6.0f + (float)frame / 6.0f - self->easeIn;
    self->frameW = easeOut;
    self->frameH = easeOut;
    return frame == EASE_STEP_FRAMES;
}
