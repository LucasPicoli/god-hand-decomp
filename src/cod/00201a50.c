/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/sftrnHn.h"

extern int GuardedCall_00329FD0_329F98(void *hn);
extern void func_0032A160(void *hn, int *ntime, int *tunit);
extern int Obj0000_Get_D_003EEA70_360C58(void);
extern void sfbuf_DestroySjSub(void *sj, int kind);
extern void sfply_ChkCondDfl(void);
extern void sfply_FixAvPlay(void *p);
extern void sfply_AdjustSyncMode(void *p);
extern void sfply_AdjustEtrg(void *p);

__attribute__((section(".text.sfadxt_GetTimeTst")))
void sfadxt_GetTimeTst(void *tst, void *hn, int *ptmr, int *ptunit)
{
    SftimStamp a;
    SftimStamp b;
    SftimStamp c;
    int ntime;
    int tunit;

    D_003EE0A4 = GuardedCall_00329FD0_329F98(hn);
    func_0032A160(hn, &ntime, &tunit);
    a.time = ntime;
    a.unit = tunit;
    b.time = UTY_GetTmr();
    b.unit = Obj0000_Get_D_003EEA70_360C58();
    SFTST_Calc(tst, &a, &b, &c);
    *ptmr = (int)c.time;
    *ptunit = (int)c.unit;
}

__attribute__((section(".text.SFBUF_DestroySj")))
void SFBUF_DestroySj(void *sj)
{
    sfbuf_DestroySjSub(sj, 0);
    sfbuf_DestroySjSub(sj, 1);
    sfbuf_DestroySjSub(sj, 2);
}

__attribute__((section(".text.func_00201A50")))
int func_00201A50(void)
{
    return sceCdDiskReady(1) == 2;
}

__attribute__((section(".text.SFPLY_Init")))
void SFPLY_Init(void)
{
    sfply_ChkCondDfl();
    D_003EE304 = 0;
}

__attribute__((section(".text.sfply_AdjustPrepEnd")))
void sfply_AdjustPrepEnd(void *p)
{
    sfply_FixAvPlay(p);
    sfply_AdjustSyncMode(p);
    sfply_AdjustEtrg(p);
}
