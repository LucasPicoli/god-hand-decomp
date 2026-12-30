/* TU: CasinoWork [casino] - recovered C++ class. */
#include "godhand/cCoreSave.h"
#include "godhand/player.h"

__attribute__((section(".text.CasinoWork_ResetWarmUpRoom")))
void CasinoWork_ResetWarmUpRoom(int *a0)
{
    cGameObj *obj;
    int i;
    int v;

    obj = Getplayer();
    v = a0[1];
    if (v >= obj->hpMax) {
        obj->hp = obj->hpMax;
    } else {
        obj->hp = v;
    }
    cCoreSave_setVital(&D_00569B70, a0[1]);
    cHeatSys_SetHeatGage(&D_005CB000, *(float *)((char *)a0 + 0x8));
    cCoreSave_setLevelPoint(&D_00569B70, *(short *)((char *)a0 + 0xC));
    cCoreSave_clearGodItem(&D_00569B70);
    for (i = 0; i < *(unsigned short *)((char *)a0 + 0xE); i++) {
        cCoreSave_addGodItem(&D_00569B70, 1);
    }
    *a0 = *a0 & -2;
}
