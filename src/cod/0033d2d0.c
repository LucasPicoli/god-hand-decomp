/* cygnus-2.96 matched TU. */
#include "godhand/adxbObj.h"

extern int *GetD003EEA90_360D18(void);
extern void func_0035FE20(int a0, int a1, int a2);

__attribute__((section(".text.CFTPS2_InitMaxAlpha")))
int CFTPS2_InitMaxAlpha(void) {
    *GetD003EEA90_360D18() = 0;
    return CFT_SetMaxAlpha(0x80);
}

__attribute__((section(".text.ADXB_EvokeExpandMono")))
void ADXB_EvokeExpandMono(ADX_BASIC *adxb, Sint32 nblk) {
    AdxDecPara *dp = &adxb->dp;
    AdxDec *xpd = adxb->xpd;
    func_0033FA70(xpd, dp->ibuf, nblk, dp->pcmbuf + dp->wpos, 0);
    ADXPD_Start(xpd);
}

__attribute__((section(".text.SFX_ShiftYccPtrByPix")))
void SFX_ShiftYccPtrByPix(int a0, int a1, int a2) {
    int u = (a2 / 2) * 2;
    int v = (a1 / 2) * 2;
    func_0035FE20(a0 + 0x4, u, v);
    func_0035FE20(a0 + 0x14, u >> 1, v >> 1);
    func_0035FE20(a0 + 0x24, u >> 1, v >> 1);
}
