/* sn-2.95.3-136 matched TU. */
#include "godhand/cArea.h"
#include "godhand/cCoreSave.h"
#include "godhand/cCamManager.h"
#include "godhand/CustomIDWork.h"

extern int __builtin_delete();
extern int cCamManager_setSubScrCamera();

/* clone */

/* Constructor: clears the first word and the four animation flag words, and detaches the object. */
__attribute__((section(".text.CustomIDWork__ctor")))
CustomIDWork *CustomIDWork__ctor(CustomIDWork *self) {
    self->unk00 = 0;
    self->localFlags = 0;
    self->offsFlags = 0;
    self->colorFlags = 0;
    self->scaleFlags = 0;
    self->obj = 0;
    return self;
}

/* clone */

/* Blends the colour from `from` to `to` over `frames` frames (0 counts as 1); nothing when
 * no object is attached. */
__attribute__((section(".text.CustomIDWork_SetColorAnimNormal_2D68D8")))
void CustomIDWork_SetColorAnimNormal_2D68D8(CustomIDWork *self, COL from, COL to,
                                            unsigned short frames) {
    if (self->obj != 0) {
        self->colorFrom = from;
        self->colorFlags = CIDW_ANIM_ON | CIDW_ANIM_LINEAR;
        self->colorTo = to;
        self->colorTotal = frames;
        if (frames == 0) {
            self->colorTotal = 1;
        }
        self->colorCount = 0;
    }
}

/* clone */


__attribute__((section(".text.CustomIDWork__dtor")))
void CustomIDWork__dtor(int a0, int a1) {
    if (a1 & 1) {
        __builtin_delete();
    }
}

/* clone */



__attribute__((section(".text.Poker_SetPokerCamera")))
void Poker_SetPokerCamera(int a0, float *a1, float *a2) {
    float *dst1;
    float *dst2;

    cCamManager_setSubScrCamera(&D_00463050, 0);
    *(int *)(a0 + 0x304C) = (int)&D_00463050.subScr;
    dst1 = &D_00463050.subScr.eye.x;
    if (a1 != dst1) {
        dst1[0] = a1[0];
        dst1[1] = a1[1];
        dst1[2] = a1[2];
    }
    dst2 = (float *)(*(int *)(a0 + 0x304C) + 0x200);
    if (dst2 != a2) {
        dst2[0] = a2[0];
        dst2[1] = a2[1];
        dst2[2] = a2[2];
    }
}

/* clone */



extern int func_001F85D0(cArea *self, float *pt, float scale);
extern int func_001F8810(cArea *self, float *pt, float scale);

__attribute__((section(".text.cArea_HitCheck")))
int cArea_HitCheck(cArea *self, float *pt, float scale) {
    switch (self->type) {
    case CAREA_TYPE_QUAD:
        return func_001F85D0(self, pt, scale);
    case CAREA_TYPE_CIRCLE:
        return func_001F8810(self, pt, scale);
    }
    return 0;
}

/* clone */

__attribute__((section(".text.cCoreSave_setCasinoTicketNum")))
void cCoreSave_setCasinoTicketNum(cCoreSave *self, int num) {
    if (!self->data)
        return;
    self->data->casinoTicketNum = num;
    if (self->data->casinoTicketNum > CORESAVE_KEY_MAX)
        self->data->casinoTicketNum = CORESAVE_KEY_MAX;
    if (self->data->casinoTicketNum < 0)
        self->data->casinoTicketNum = 0;
}
