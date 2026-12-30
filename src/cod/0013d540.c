/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cCockGameOver.h"
#include "godhand/CustomIDWork.h"


/* func_0013D540 — sn-2.95.3-136, --call-loop-pad.
   The CustomIDWork_Main sweep (for j=4; j>=0; j--) is the padded call-loop
   (bgez close). */

__attribute__((section(".text.func_0013D540")))
void func_0013D540(cCockGameOver *self) {
    unsigned short i;
    int j;
    cIDBaseObj *pD0;
    CustomIDWork *p;

    for (i = 0; i < COCKGAMEOVER_ENT_NUM; i++) {
        self->ent[i] = cIDBase_getIDWork(&self->base, i);
    }

    switch (self->step) {
    case 0:
        IconScreen_stepGrow(self);
        break;
    case 1:
        func_0013D7B0(self);
        break;
    case 2:
        IconScreen_waitChildDone(self);
        break;
    }

    if ((D_00569B70.data->flags & 0x04000000) != 0) {
        self->ent[1]->flags |= IDENT_FLAG_NO_DRAW;
        self->ent[4]->flags |= IDENT_FLAG_NO_DRAW;
        self->ent[0]->flags |= IDENT_FLAG_NO_DRAW;
        cCockGameOver_flashIntro(self);
    }

    pD0 = &self->base2;
    p = self->cw;
    for (j = COCKGAMEOVER_CW_NUM - 1; j >= 0; j--) {
        CustomIDWork_Main(p);
        p++;
    }
    cIDBase_move(pD0);
    cIDBase_move(&self->base);
}
