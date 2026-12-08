/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cCockGameOver.h"

extern void CustomIDWork_Main(void *p);

/* func_0013D540 — sn-2.95.3-136, --call-loop-pad.
   The CustomIDWork_Main sweep (for j=4; j>=0; j--) is the padded call-loop
   (bgez close). */

__attribute__((section(".text.func_0013D540")))
void func_0013D540(void *this) {
    char *base = (char *)this;
    cCockGameOver *o = this;
    unsigned short i;
    int j;
    cIDBaseObj *pD0;
    char *p;

    for (i = 0; i < COCKGAMEOVER_ENT_NUM; i++) {
        o->ent[i] = cIDBase_getIDWork(&o->base, i);
    }

    switch (o->step) {
    case 0:
        IconScreen_stepGrow(o);
        break;
    case 1:
        func_0013D7B0(o);
        break;
    case 2:
        IconScreen_waitChildDone(o);
        break;
    }

    if ((D_00569B70.data->flags & 0x04000000) != 0) {
        o->ent[1]->flags |= IDENT_FLAG_NO_DRAW;
        o->ent[4]->flags |= IDENT_FLAG_NO_DRAW;
        o->ent[0]->flags |= IDENT_FLAG_NO_DRAW;
        cCockGameOver_flashIntro(o);
    }

    pD0 = &o->base2;
    p = base + 0x120;
    for (j = 4; j >= 0; j--) {
        CustomIDWork_Main(p);
        p += 0x7C;
    }
    cIDBase_move(pD0);
    cIDBase_move(this);
}
