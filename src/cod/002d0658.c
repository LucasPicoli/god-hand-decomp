/* sn-2.95.3-136: func_002D0658, sets the volume of BGM table entry `id` (0 = default), fading all others. */
#include "godhand/cSnd.h"
#include "godhand/gameWork.h"

typedef struct {
    unsigned short id;
    short vol;
    char unk4[8];
} BgmEnt;

extern BgmEnt *func_002D05D8(cSnd *snd, int group, int *count);

__attribute__((section(".text.func_002D0658")))
void func_002D0658(cSnd *snd, int vol, int id, float t)
{
    BgmEnt *e;
    int count;
    int i;

    if (snd->unk30 == 0)
        return;
    if (vol == 0)
        vol = (int)0x80000000;
    e = func_002D05D8(snd, id >> 8, &count);
    if (e == 0)
        return;
    cSnd_SetBgmFadeOutTimeAll(snd, t);
    for (i = 0; i < count; i++, e++) {
        if (e->id == id) {
            e->vol = vol;
            if (id == D_007474A0.room)
                snd->bgmDefAttr = vol;
            return;
        }
    }
}
