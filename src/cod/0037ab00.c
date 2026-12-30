/* sn-2.95.3-136: func_0037AB00, what editing a row of the menu's SSQ record (0x12C) does: loop flag
 * or replay event. */
#include "godhand/SndSlot.h"
#include "godhand/menuCtl.h"

__attribute__((section(".text.func_0037AB00")))
void func_0037AB00(MenuActObj *a)
{
    SndSsqParam *s = &a->ssq;

    switch (a->idx) {
    case 3:
        if (a->snd != 0 && GetSoundEntryStatus_375EF8(a->snd) != 0) {
            s->paraChg = 1;
            BuildSoundEventCd0_375CD0(a->snd, s);
        }
        break;
    case 10:
        if (s->unk26 == -1)
            s->flags |= 1;
        else
            s->flags &= ~1;
        break;
    }
}
