/* cygnus-2.96 matched TU. */
#include "godhand/sftimTrk.h"

typedef struct Obj_34B2F0 {
    void *f0;
    char pad4[0x2C];
    int f30;
} Obj_34B2F0;

extern void sfadxt_DoPause(void *hn, int sw);
extern int sfadxt_IsEndDecinfo(void *ax);

extern void sfadxt_GetTimeOneFrmAudio(void *hn, int *tm, int sfreq);

extern void SFTST_GoNextFrame(void *p, SftimStamp *t2);

__attribute__((section(".text.SFADXT_Pause")))
int SFADXT_Pause(void *hn, unsigned int sw)
{
    SftimStamp t2;
    int tm;
    Obj_34B2F0 *p;
    void *ax;
    int n;
    int sfreq;
    int r;

    p = *(Obj_34B2F0 **)((char *)hn + 0x2004);
    ax = p->f0;
    switch (sw) {
    case 0:
        p->f30 = 0;
        sfadxt_DoPause(hn, 0);
        break;
    case 1:
        sfadxt_DoPause(hn, sw);
        break;
    case 2:
        if (sfadxt_IsEndDecinfo(ax) != 0) {
            sfreq = func_0032A530(ax);
            sfadxt_GetTimeOneFrmAudio(hn, &tm, sfreq);
            n = tm + p->f30;
            r = func_0032B4E8(ax, n);
            t2.time = tm;
            t2.unit = sfreq;
            p->f30 = n - r;
            SFTST_GoNextFrame((char *)hn + 0x1020, &t2);
        }
        break;
    }
    return 0;
}
