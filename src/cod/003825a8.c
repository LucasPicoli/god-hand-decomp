/* sn-2.95.3-136: func_003825A8, applies the per-track left/right volume tables to every track of a player. */
#include "godhand/menuCtl.h"
extern void *func_0032DCD0(void *ply, int n);
extern void func_0032A6D0(void *adxt, int ch, int vol);

__attribute__((section(".text.func_003825A8")))
void func_003825A8(void *unused, SndMixer *v)
{
    MenuSndInfo *trk = &v->info;
    void *adxt;
    int i;

    for (i = 0; i < trk->track; i++) {
        adxt = func_0032DCD0(trk->ply, i);
        func_0032A6D0(adxt, 0, v->snd.panL[i + 1]);
        func_0032A6D0(adxt, 1, v->snd.panR[i + 1]);
    }
}
