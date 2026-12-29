/* cygnus-2.96 matched TU. */
#include "godhand/adxf.h"
#include "godhand/globals.h"


__attribute__((section(".text.adxf_SetCmdHstry")))
void adxf_SetCmdHstry(int a, int b, int c, int d, int e) {
    int i;
    AdxfCmdHstry *slot;

    i = D_003EB830;
    i = i % ADXF_HSTRY_NUM;
    slot = &D_003EB710[i];
    D_003EB830 = i;
    if (b == 0) {
        D_003EB810[a] = D_003EB810[a] + 1;
    }
    slot->prm[2] = e;
    slot->cmd = a;
    slot->fg = b;
    slot->prm[0] = c;
    slot->prm[1] = d;
    D_003EB830 = D_003EB830 + 1;
    slot->ncall = D_003EB810[a];
}
