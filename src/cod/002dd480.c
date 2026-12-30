/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cGameObj.h"
#include "godhand/heapArena.h"
#include "godhand/newlibString.h"
#include "godhand/cGameObjFn.h"
#include "godhand/cEmManage.h"
#include "godhand/player.h"
#include "godhand/cObj21C0.h"

__attribute__((section(".text.func_002DD480")))
void func_002DD480(cGameObj *a0) {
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
    *(char *)((char *)a0 + 0x2F5) = 0x1F;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)a0, 0);
    func_00129718(o, a0, 0x1F);
}

__attribute__((section(".text.func_002DD540")))
void func_002DD540(cGameObj *a0) {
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
    *(char *)((char *)a0 + 0x2F5) = 0x20;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)a0, 0);
    func_00129718(o, a0, 0x20);
}

__attribute__((section(".text.func_002DD600")))
void func_002DD600(cGameObj *a0) {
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
    *(char *)((char *)a0 + 0x2F5) = 0x21;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)a0, 0);
    func_00129718(o, a0, 0x21);
}

/* clone */



__attribute__((section(".text.__builtin_vec_new")))
void *__builtin_vec_new(unsigned int size) {
    return _MemoryAlloc(size, 0x10, D_003C3CF0);
}

/* clone */






__attribute__((section(".text.func_00318138")))
void *func_00318138(void)
{
    void *p;
    if (!(D_00747A34 & 0x100000))
    {
        p = _MemoryAlloc(0x790, 0x10, &D_00754220);
        if (p != 0)
        {
            func_003A52F0(p, 0, 0x790);
            return func_001C9140(p);
        }
    }
    return 0;
}

/* clone */



__attribute__((section(".text.func_0031C890")))
void *func_0031C890(unsigned int size) {
    return _MemoryAlloc(size, 0x10, D_003C3CF0);
}
