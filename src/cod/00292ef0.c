/* SN ProDG ee-gcc 2.95.3 matched TU. */
#include "godhand/adxPly.h"
#include "godhand/cEmManage.h"
#include "godhand/globals.h"

extern void NoOp_33E6A8(int);
extern void NoOp_33E6B0(void);

/* Raises the big-hit effect wait to at least wait. */
__attribute__((section(".text.cEmManage_SetBigHitEffWait")))
void cEmManage_SetBigHitEffWait(cEmManage *self, int wait) {
    if (self->bigHitEffWait < wait)
        self->bigHitEffWait = wait;
}

__attribute__((section(".text.SRD_SetHistory")))
void SRD_SetHistory(int a0) {
    D_003D8478 = D_003D847C;
    D_003D847C = a0;
}

__attribute__((section(".text.GuardedCall_00329FD0_329F98")))
int GuardedCall_00329FD0_329F98(AdxPly *adxt) {
    int r;
    NoOp_33E6A8((int)adxt);     /* cast: it takes an int */
    r = func_00329FD0(adxt);
    NoOp_33E6B0();
    return r;
}
