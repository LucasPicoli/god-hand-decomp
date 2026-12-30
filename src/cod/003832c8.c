#include "godhand/menuCtl.h"

extern void *func_0032DCD0(void *ply, int n);
extern void func_0032A6D0(void *adxt, int a1, int a2);

__attribute__((section(".text.func_003832C8")))
void func_003832C8(void *ctl, MenuPage *m, unsigned char multi)
{
    MenuSndInfo *g;
    MenuInfo *info;
    int i;
    void *h;

    if (multi) {
        g = &m->aix;
        for (i = 0; i < g->track; i++) {
            h = func_0032DCD0(g->ply, i);
            func_0032A6D0(h, 0, m->panL[i + 1]);
            func_0032A6D0(h, 1, m->panR[i + 1]);
        }
    } else {
        info = &m->info;
        /* (void *): MenuInfo keeps the player handle as an int */
        func_0032A6D0((void *)info->handle, 0, m->panL[0]);
        func_0032A6D0((void *)info->handle, 1, m->panR[0]);
    }
}
