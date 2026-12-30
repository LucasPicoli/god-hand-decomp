/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136 candidate. */

#include "godhand/cFont.h"
#include "godhand/cMessDrawFont.h"
extern void *cMessage_getMessageAddr(void *a, int b);
extern void *D_003C23A4;
extern int Obj0000_Get_D_003C23A4_By_Short_A1p2_2B1270(cMessDrawFont *self, unsigned short *text);

extern void func_002A53A8(void *d, int w, float x, float y, float z);


__attribute__((section(".text.func_002B0208")))
void func_002B0208(cMessDrawFont *self, cMessDrawFrame *frame)
{
    unsigned int n;
    unsigned int i;
    int p;
    int d;
    int val;
    int lim;
    int r;
    unsigned short w;
    float x;
    float y;

    x = self->unk88;
    lim = self->charNum;
    y = self->unk8C;
    val = Obj0000_Get_D_003C23A4_By_Short_A1p2_2B1270(self, self->cursor);
    n = func_002AF348(val);
    p = 1;
    for (i = 1; i < n; i++) p *= 10;
    if ((self->flags & 1) != 0) {
        y += (self->unk34[1] + 12.0f) * self->zoomY;
    }
    while (p != 0) {
        d = val / p;
        lim += 0x1E;
        w = ((unsigned short *)cMessage_getMessageAddr(D_003C23A4, 4))[d];
        D_003C2380.font->state.unk18 = frame->scale * self->charW * self->zoomX;
        D_003C2380.font->state.unk1C = frame->scale * self->charH * self->zoomY;
        func_002A52E8(D_003C2380.font, frame->colour);
        func_002A53A8(D_003C2380.font, w, x, y, 65535.0f);
        r = func_002A4B20(D_003C2380.font, w);
        x += r * (frame->scale * self->charW * self->zoomX)
             + self->unk2C[0] * self->zoomX;
        val -= d * p;
        if (self->drawLimit < lim) break;
        p /= 10;
    }
}
