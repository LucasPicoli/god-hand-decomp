/* sn-2.95.3-136 matched TU. */
#include "godhand/cCockGameOver.h"
#include "godhand/cCoreSave.h"
#include "godhand/cGame.h"
#include "godhand/cSnd.h"
#include "godhand/gameWork.h"
#include "godhand/menuKey.h"

/* Step 1 of the game-over panel: move the continue/quit choice with left and
 * right, commit it on OK and re-run cIDBase_move. Once ent[1] is drawn and its
 * jit[4] counter reaches 0x10, show ent[8] and re-run cIDBase_move. */
__attribute__((section(".text.func_0013D7B0")))
void func_0013D7B0(cCockGameOver *self)
{
    if ((D_007474A0.trg & MENU_KEY_RIGHT) && self->on == 1) {
        self->ent[3]->flags &= ~IDENT_FLAG_NO_DRAW;
        func_002AC9B8(&self->base, self->ent[3], 0);
        self->ent[2]->flags |= IDENT_FLAG_NO_DRAW;
        self->on = 0;
        cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_MOVE, -1, -1, 0, 0);
    } else if ((D_007474A0.trg & MENU_KEY_LEFT) && self->on == 0) {
        self->ent[2]->flags &= ~IDENT_FLAG_NO_DRAW;
        func_002AC9B8(&self->base, self->ent[2], 0);
        self->ent[3]->flags |= IDENT_FLAG_NO_DRAW;
        self->on = 1;
        cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_MOVE, -1, -1, 0, 0);
    }

    if (D_007474A0.trg & MENU_KEY_OK) {
        self->base.playing = 1;
        cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_OK, -1, -1, 0, 0);
        if (self->on == 1) {
            cCoreSave_addContinueNum(&D_00569B70);
            D_005CAC90.unk004 += 1;
            self->ent[5]->flags &= ~IDENT_FLAG_NO_DRAW;
            func_002AC9B8(&self->base, self->ent[5], 0);
            self->ent[2]->flags |= IDENT_FLAG_NO_DRAW;
        } else {
            self->ent[6]->flags &= ~IDENT_FLAG_NO_DRAW;
            func_002AC9B8(&self->base, self->ent[6], 0);
            self->ent[3]->flags |= IDENT_FLAG_NO_DRAW;
        }
        self->ent[0]->flags &= ~IDENT_FLAG_NO_DRAW;
        self->ent[9]->flags &= ~IDENT_FLAG_NO_TINT;
        func_002AC9B8(&self->base, self->ent[9], 0);
        func_002AC9B8(&self->base, self->ent[0], 0);
        cIDBase_move(&self->base);
        self->step++;
    }

    if (self->ent[1]->jit[4] >= 0x10 &&
        !(self->ent[1]->flags & IDENT_FLAG_NO_DRAW)) {
        self->ent[8]->flags &= ~IDENT_FLAG_NO_DRAW;
        cIDBase_move(&self->base);
    }
}
