/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

extern void func_00350040(void *hn);

__attribute__((section(".text.sfmps_ReprocessHdr")))
int sfmps_ReprocessHdr(void *hn, void **pp, void *ctx)
{
    int a;
    int b;
    void *st;
    char *sub;
    int r1;
    int r2;

    sub = (char *)ctx + 0x30;
    st = *pp;
    r1 = MPS_DecHd(st, sub, *(int *)(sub + 0x160), &a, &b);
    r2 = MPS_DecHd(st, (char *)ctx + 0xE0, *(int *)(sub + 0x164), &a, &b);
    if (r1 != 0 || r2 != 0) {
        return SFLIB_SetErr(hn, 0xFF000D0DU);
    }
    return 0;
}

typedef struct Hd_34FF98 {
    int f0;
    int pad4[5];
    long long f18;
    long long f20;
    int f28;
    int f2C;
} Hd_34FF98;

typedef struct Sub_34FF98 {
    int pad0[4];
    long long f10;
    int pad18[5];
    int f2C;
    int f30;
} Sub_34FF98;






__attribute__((section(".text.SFMPS_Seek")))
int SFMPS_Seek(void *hn)
{
    Hd_34FF98 *hd;
    Sub_34FF98 *sub;
    char *tm;
    int err;

    hd = sfmps_GetHd(hn);
    if (hd == 0) return 0;
    if (hd->f0 == 0) return 0;
    sub = *(Sub_34FF98 **)((char *)hn + 0x1F7C);
    SFHDS_ReprocessHdr(hn);
    func_00350040(hn);
    tm = (char *)hn + 0xD30;
    err = sfmps_ReprocessHdr(hn, sub, hd);
    if (err != 0) return err;
    sub->f2C = hd->f28;
    sub->f30 = hd->f2C;
    *(long long *)(tm + 0x150) = hd->f18;
    *(long long *)((char *)sub + 0x10) = hd->f20;
    return 0;
}
