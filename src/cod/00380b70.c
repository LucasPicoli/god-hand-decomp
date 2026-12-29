/* sn-2.95.3-136 matched TU. */
/* 0x380B70, sound menu: start the slot's stream on its file. */
#include "godhand/menuCtl.h"

#define STDSTRING_EMPTY D_0045C4D0            /* "" */
#include "godhand/StdStringInl.h"

extern void func_0032B188(int, int);
extern void func_0032B300(int, int);             /* ADXT_Pause */
extern void ADXT_SetOutVol(int, int);
extern void func_0032A6D0(int, int, int);        /* ADXT_SetOutPan */
extern void ADXT_StartFname(int, const char *);

__attribute__((section(".text.func_00380B70")))
int func_00380B70(MenuCtl *self, MenuSlot *slot)
{
    MenuInfo *info = &slot->info;
    StdString dir;
    int r;

    r = func_00380AE8(self, info, slot);
    if (r != 0) {
        slot->result = r;
        return 1;
    }
    func_0032B188(info->handle, 1);
    ADXT_SetOutVol(info->handle, slot->unk04);
    func_0032A6D0(info->handle, 0, slot->unk08);
    func_0032A6D0(info->handle, 1, slot->unk0A);

    StdString_initText(&dir, D_0045C4C0);
    StdString_append(&dir, StdString_cStr(&self->name[self->slotNo]));
    ADXT_StartFname(info->handle, StdString_cStr(&dir));
    slot->kind = 0;
    func_0032B300(info->handle, 0);
    StdStringRep_release(STDSTRING_REP(&dir));
    return 0;
}
