/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cIDManager.h"
#include "godhand/DispMgr.h"
#include "godhand/cSubScrMap.h"
#include "godhand/globals.h"
#include "godhand/cIDBase.h"
#include "godhand/gameWork.h"

extern void func_00162B18();
extern void func_00162C98();
extern void func_001630E8();

__attribute__((section(".text.func_001627D8")))
void func_001627D8(cSubScrMap *self) {
    int i;
    unsigned long t;

    Obj0000_Set_Fields_68_6C_From_D_007474A0_1615D0(&self->obj);
    self->result = 0;
    self->choice = 0;
    if (func_00161500(&self->obj, D_0041F430) != 0) {
        cIDManager_setIDData(*D_003C2384, 7, self->obj.resHandle);
        cIDBase_initialize(&self->obj.base, 7, 0);
        cIDBase_restartAnim(&self->obj.base);
        cIDBase_setPackedMessData(&self->obj.base, 7, 1);
        self->obj.result = 3;
    }
    for (i = 0; i < 0x1C; i++) {
        self->ent[i] = cIDBase_getIDWork(&self->obj.base, i);
    }
    for (i = 1; i < 9; i++) {
        self->ent[i + 8]->flags |= IDENT_FLAG_NO_DRAW;
        if (cCoreSave_ckClearStage(&D_00569B70, (unsigned short)i) == 0) {
            continue;
        }
        switch (i) {
        case 1:
            self->ent[1]->flags &= ~IDENT_FLAG_NO_DRAW;
            self->ent[9]->flags &= ~IDENT_FLAG_NO_DRAW;
            break;
        case 2:
            self->ent[2]->flags &= ~IDENT_FLAG_NO_DRAW;
            self->ent[10]->flags &= ~IDENT_FLAG_NO_DRAW;
            break;
        case 3:
            self->ent[3]->flags &= ~IDENT_FLAG_NO_DRAW;
            self->ent[11]->flags &= ~IDENT_FLAG_NO_DRAW;
            break;
        case 4:
            self->ent[4]->flags &= ~IDENT_FLAG_NO_DRAW;
            self->ent[12]->flags &= ~IDENT_FLAG_NO_DRAW;
            break;
        case 5:
            self->ent[5]->flags &= ~IDENT_FLAG_NO_DRAW;
            self->ent[13]->flags &= ~IDENT_FLAG_NO_DRAW;
            self->ent[6]->flags &= ~IDENT_FLAG_NO_DRAW;
            break;
        case 6:
            self->ent[7]->flags &= ~IDENT_FLAG_NO_DRAW;
            self->ent[14]->flags &= ~IDENT_FLAG_NO_DRAW;
            break;
        case 7:
            self->ent[8]->flags &= ~IDENT_FLAG_NO_DRAW;
            self->ent[15]->flags &= ~IDENT_FLAG_NO_DRAW;
            break;
        case 8:
            self->ent[16]->flags &= ~IDENT_FLAG_NO_DRAW;
            break;
        }
    }
    switch (self->obj.sel) {
    case 0:
        self->cursor = 0;
        func_00162B18(self);
        break;
    case 1:
        self->cursor = 0;
        func_00162C98(self);
        break;
    case 2:
        t = D_00747A24;
        if (((t >> 6) & 1) == 1) {
            self->cursor = 1;
            cCockPlBar_initData(&Cockpit->plBar);
        } else {
            self->cursor = 0;
        }
        func_001630E8(self);
        break;
    case 3:
        t = D_00747A24;
        if (((t >> 6) & 1) == 1) {
            self->cursor = 1;
            cCockPlBar_initData(&Cockpit->plBar);
        } else {
            self->cursor = 0;
        }
        func_001630E8(self);
        break;
    }
}
