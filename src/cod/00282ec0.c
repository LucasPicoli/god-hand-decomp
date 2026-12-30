/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/globals.h"
#include "godhand/cGameObj.h"
#include "godhand/cIDManager.h"
#include "godhand/cModelSetup.h"
#include "godhand/cGameObjFn.h"
#include "godhand/cEmManage.h"
#include "godhand/player.h"

extern void Obj0000_Set_Field_424_1595E8(void *a, int b);

__attribute__((section(".text.func_00282EC0")))
int func_00282EC0(char *a0) {
    void *m1;
    void *m2;
    Obj0000_Set_Field_424_1595E8(a0, 0);
    m1 = SearchData(*(void **)(a0 + 0x304), &D_00448778, 0);
    m2 = SearchData(*(void **)(a0 + 0x304), &D_00448780, 0);
    if (m2 != 0) {
        return cModel_setupModel((cModel *)a0, m1, m2, 0, 0);
    }
    return 0;
}

__attribute__((section(".text.func_002DD7B0")))
void func_002DD7B0(cGameObj *a0) {
    pl00 *o;
    cEmManage *g;
    o = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (a0 == 0) return;
    if (o->base.hp <= 0) return;
    if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(o) != 0) return;
    g = &D_005864F0;
    if (g->slotWait > 0) return;
    if (cEmManage_CkPlCatched(g) != 0) return;
    *(char *)((char *)a0 + 0x2F6) = 0;
    *(char *)((char *)a0 + 0x2F7) = 0;
    a0->hitFlash = 30.0f;
    *(char *)((char *)a0 + 0x2F4) = 1;
    *(char *)((char *)a0 + 0x2F5) = 0x24;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)a0, 0);
    func_00129718(o, a0, 0x23);
}

__attribute__((section(".text.func_002DD870")))
void func_002DD870(cGameObj *a0) {
    pl00 *o;
    cEmManage *g;
    o = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (a0 == 0) return;
    if (o->base.hp <= 0) return;
    if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(o) != 0) return;
    g = &D_005864F0;
    if (g->slotWait > 0) return;
    if (cEmManage_CkPlCatched(g) != 0) return;
    *(char *)((char *)a0 + 0x2F6) = 0;
    *(char *)((char *)a0 + 0x2F7) = 0;
    a0->hitFlash = 30.0f;
    *(char *)((char *)a0 + 0x2F4) = 1;
    *(char *)((char *)a0 + 0x2F5) = 0x25;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)a0, 0);
    func_00129718(o, a0, 0x24);
}

__attribute__((section(".text.func_002DD930")))
void func_002DD930(cGameObj *a0) {
    pl00 *o;
    cEmManage *g;
    o = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (a0 == 0) return;
    if (o->base.hp <= 0) return;
    if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(o) != 0) return;
    g = &D_005864F0;
    if (g->slotWait > 0) return;
    if (cEmManage_CkPlCatched(g) != 0) return;
    *(char *)((char *)a0 + 0x2F6) = 0;
    *(char *)((char *)a0 + 0x2F7) = 0;
    a0->hitFlash = 30.0f;
    *(char *)((char *)a0 + 0x2F4) = 1;
    *(char *)((char *)a0 + 0x2F5) = 0x26;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)a0, 0);
    func_00129718(o, a0, 0x25);
}

__attribute__((section(".text.func_002DD9F0")))
void func_002DD9F0(cGameObj *a0) {
    pl00 *o;
    cEmManage *g;
    o = (pl00 *)Getplayer(); /* (pl00 *): the player is a pl00, which starts with a cGameObj */
    if (a0 == 0) return;
    if (o->base.hp <= 0) return;
    if (Obj0000_IsSet_Field_15F4_Bit_400000_10B698(o) != 0) return;
    g = &D_005864F0;
    if (g->slotWait > 0) return;
    if (cEmManage_CkPlCatched(g) != 0) return;
    *(char *)((char *)a0 + 0x2F6) = 0;
    *(char *)((char *)a0 + 0x2F7) = 0;
    a0->hitFlash = 30.0f;
    *(char *)((char *)a0 + 0x2F4) = 1;
    *(char *)((char *)a0 + 0x2F5) = 0x27;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)a0, 0);
    func_00129718(o, a0, 0x26);
}
