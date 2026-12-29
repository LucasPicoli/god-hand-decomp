/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/eeKernel.h"

extern int iWakeupThread(int id);

#include "godhand/sync.h"


__attribute__((section(".text._sceSDC")))
void _sceSDC(unsigned int start, unsigned int end)
{
    int i;
    unsigned int t;

    for (i = 0; i < 0x1000; i += 0x40) {
        GH_SYNC();
        GH_CACHE(0x10, 0x0, i);
        GH_SYNC();
        GH_MFC0_TAGLO(t);
        t = (t & 0xFFFFF000U) + i;
        if (t >= start && t <= end) {
            GH_SYNC();
            GH_CACHE(0x14, 0x0, i);
            GH_SYNC();
        }
        GH_SYNC();
        GH_CACHE(0x10, 0x1, i);
        GH_SYNC();
        GH_MFC0_TAGLO(t);
        t = (t & 0xFFFFF000U) + i;
        if (t >= start && t <= end) {
            GH_SYNC();
            GH_CACHE(0x14, 0x1, i);
            GH_SYNC();
        }
        GH_SYNC();
    }
}

#include "godhand/sync.h"


__attribute__((section(".text._sceIDC")))
void _sceIDC(unsigned int start, unsigned int end)
{
    int i;
    unsigned int t;

    for (i = 0; i < 0x1000; i += 0x40) {
        GH_SYNC();
        GH_CACHE(0x10, 0x0, i);
        GH_SYNC();
        GH_MFC0_TAGLO(t);
        t = (t & 0xFFFFF000U) + i;
        if (t >= start && t <= end) {
            GH_SYNC();
            GH_CACHE(0x16, 0x0, i);
            GH_SYNC();
        }
        GH_SYNC();
        GH_CACHE(0x10, 0x1, i);
        GH_SYNC();
        GH_MFC0_TAGLO(t);
        t = (t & 0xFFFFF000U) + i;
        if (t >= start && t <= end) {
            GH_SYNC();
            GH_CACHE(0x16, 0x1, i);
            GH_SYNC();
        }
        GH_SYNC();
    }
}

#include "godhand/eesyscall.h"








__attribute__((section(".text.iWakeupThread_3B0A40")))
int iWakeupThread_3B0A40(int id)
{
    int me;
    ThreadReqRing *q;
    int i;

    EE_SYSCALL_R(-0x2F, me);
    if (me != id) {
        return iWakeupThread(id);
    }
    if ((unsigned int)me >= 0x100 || D_003FAE48 == 0) {
        return -1;
    }
    q = &D_0077DF98;
    i = q->wr & 0x1FF;
    q->wr = i + 1;
    q->ent[i].cmd = 0;
    q->ent[i].arg = me;
    iSignalSema(D_0077DF90);
    return me;
}
