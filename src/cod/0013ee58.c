/* sn-2.95.3-136: func_0013EE58, scroll two UV channels by 0.03 a frame (wrapping) into ID works 0
 * and 1, ramp barLen and slide from channel 0 into ID work 2, and show ID work 3 with the message
 * in msg. */
#include "godhand/cCockLoading.h"

__attribute__((section(".text.func_0013EE58")))
void func_0013EE58(cCockLoading *self)
{
    cIDBaseEnt *w[3];                   /* works 0, 1 and 3: a separate pointer for work 3 moves the frame */
    cIDBaseEnt *w2;
    unsigned short i;
    float f;

    w[0] = cIDBase_getIDWork(&self->base, 0);
    w[1] = cIDBase_getIDWork(&self->base, 1);
    w2 = cIDBase_getIDWork(&self->base, 2);
    w[2] = cIDBase_getIDWork(&self->base, 3);
    for (i = 0; i < 2; i++) {
        self->slot[i].one += 0.03f;
        self->slot[i].two += 0.03f;
        if (self->slot[i].one >= 2.0f) {
            self->slot[i].one = 0.0f;
            self->barLen = 0.0f;
            self->slide = 0.0f;
        }
        if (self->slot[i].two >= 3.0f)
            self->slot[i].two = 1.0f;
        w[i]->f70[0] = self->slot[i].two;
        w[i]->f70[2] = self->slot[i].one;
        w[i]->f70[1] = self->slot[i].copyA;
        w[i]->f70[3] = self->slot[i].copyB;
    }
    f = self->slot[0].one;
    if (f < 1.0f)
        self->barLen = f * 256.0f;
    else if (1.0f < f)
        self->slide = (f - 1.0f) * 256.0f;
    w2->posX = self->barX + self->slide;
    w2->f68 = self->barLen;
    if (self->msg != -1) {
        w[2]->flags &= ~IDENT_FLAG_NO_DRAW;
        w[2]->msg = self->msg;
    } else {
        w[2]->flags |= IDENT_FLAG_NO_DRAW;
        w[2]->msg = 0xFFFF;
    }
    cIDBase_move(&self->base);
}
