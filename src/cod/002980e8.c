/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cGameObj.h"
#include "godhand/cEvent.h"
#include "godhand/cGameObjFn.h"
#include "godhand/cEmManage.h"
#include "godhand/player.h"

extern void CostumeObj_applyPartMeshes(void);
extern void func_00297B40(void *a, void *b);
extern void CostumeObj_applyTailPartMeshes(void);
extern void SetCostumeFlagIfMatch_2982A0(void);
extern void ScrollCallback_hideLayers(void);
extern void func_00297B20(void *a, void *b);
extern void cModel_setBossMeshesB(void);
extern void func_00298C18(void);
extern void func_00298EF8(void);
extern void cModel_setBossMeshes(void);

/* clone */




__attribute__((section(".text.Forward297B40_2980E8")))
void Forward297B40_2980E8(void) {
    func_00297B40(&D_00586AF0, (void *)&CostumeObj_applyPartMeshes);
}

/* clone */




__attribute__((section(".text.Forward297B40_2981B0")))
void Forward297B40_2981B0(void) {
    func_00297B40(&D_00586AF0, (void *)&CostumeObj_applyTailPartMeshes);
}

/* clone */




__attribute__((section(".text.Forward297B40_298278")))
void Forward297B40_298278(void) {
    func_00297B40(&D_00586AF0, (void *)&SetCostumeFlagIfMatch_2982A0);
}

/* clone */




__attribute__((section(".text.Forward297B20_298310")))
void Forward297B20_298310(void) {
    func_00297B20(&D_00586AF0, (void *)&ScrollCallback_hideLayers);
}

/* clone */




__attribute__((section(".text.Forward297B40_298A50")))
void Forward297B40_298A50(void) {
    func_00297B40(&D_00586AF0, (void *)&cModel_setBossMeshesB);
}

/* clone */




__attribute__((section(".text.Forward297B20_298BF0")))
void Forward297B20_298BF0(void) {
    func_00297B20(&D_00586AF0, (void *)&func_00298C18);
}

/* clone */




__attribute__((section(".text.Forward297B40_298ED0")))
void Forward297B40_298ED0(void) {
    func_00297B40(&D_00586AF0, (void *)&func_00298EF8);
}

/* clone */




__attribute__((section(".text.Forward297B40_2991B0")))
void Forward297B40_2991B0(void) {
    func_00297B40(&D_00586AF0, (void *)&cModel_setBossMeshes);
}

__attribute__((section(".text.func_002DD300")))
void func_002DD300(cGameObj *a0) {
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
    *(char *)((char *)a0 + 0x2F5) = 0x1D;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)a0, 0);
    func_00129718(o, a0, 0x1D);
}

__attribute__((section(".text.func_002DD3C0")))
void func_002DD3C0(cGameObj *a0) {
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
    *(char *)((char *)a0 + 0x2F5) = 0x1E;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)a0, 0);
    func_00129718(o, a0, 0x1E);
}
