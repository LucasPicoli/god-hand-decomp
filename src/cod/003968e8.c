/* ee-2.9-991111 matched TU. */
#include "godhand/sceMpeg.h"
#include "godhand/eeRegs.h"

extern void *GetD003F8560_395388(void);
extern void func_003BA9F0(int);
extern void setD3_CHCR_3BA978(int);

__attribute__((section(".text.sceGsPutDispEnv")))
void sceGsPutDispEnv(void *env) {
    short *g;
    g = (short *)GetD003F8560_395388();
    if (g[3] == 1) {
        GS_PMODE = *(unsigned long *)((char *)env + 0x00);
        GS_DISPFB1 = *(unsigned long *)((char *)env + 0x10);
        GS_DISPLAY1 = *(unsigned long *)((char *)env + 0x18);
        GS_EXTDATA = *(unsigned long *)((char *)env + 0x20);
    } else {
        GS_PMODE = *(unsigned long *)((char *)env + 0x00);
        GS_SMODE2 = *(unsigned long *)((char *)env + 0x08);
        GS_DISPFB2 = *(unsigned long *)((char *)env + 0x10);
        GS_DISPLAY2 = *(unsigned long *)((char *)env + 0x18);
        GS_BGCOLOR = *(unsigned long *)((char *)env + 0x20);
    }
}

__attribute__((section(".text.sceGszbufaddr")))
short sceGszbufaddr(short a, short b, short c) {
    unsigned long *p;
    unsigned long mask = 0x0000FFFF0000FFFFUL;
    int y, z;
    p = (unsigned long *)GetD003F8560_395388();
    y = (b + 63) / 64;
    if ((a & 2) != 0)
        z = (c + 63) / 64;
    else
        z = (c + 31) / 32;
    if ((*p & mask) == 1)
        return (short)(y * z);
    return (short)(y * z * 2);
}

__attribute__((section(".text.sceIpuStopDMA")))
void sceIpuStopDMA(void *s) {
    func_003BA9F0(1);
    *(int *)((char *)s + 0x00) = D4_MADR;
    *(int *)((char *)s + 0x04) = D4_TADR;
    *(int *)((char *)s + 0x08) = D4_QWC;
    *(int *)((char *)s + 0x0C) = D4_CHCR;
    while ((IPU_CTRL & 0xF0) != 0)
        ;
    setD3_CHCR_3BA978(0);
    *(int *)((char *)s + 0x10) = D3_MADR;
    *(int *)((char *)s + 0x14) = D3_QWC;
    *(int *)((char *)s + 0x18) = D3_CHCR;
    *(int *)((char *)s + 0x1C) = IPU_BP;
    *(int *)((char *)s + 0x20) = IPU_CTRL;
}

__attribute__((section(".text.sceMpegGetPicture")))
int sceMpegGetPicture(sceMpeg *mp, unsigned int addr, int numMb) {
    MpegDec *dec;
    addr = (addr & 0x0FFFFFFFU) | 0x20000000U;
    dec = mp->sys;
    dec->csc = 1;
    dec->outBuf = addr;
    dec->maxMbs = numMb;
    dec->maxHeight = 0;
    dec->maxWidth = 0;
    return _getpic(mp);
}
