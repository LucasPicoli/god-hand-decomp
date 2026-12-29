/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/globals.h"
#include "godhand/sceMpeg.h"

extern void sceIpuSync(int, int);

__attribute__((section(".text._clearEach")))
void _clearEach(MpegDec *m) {
    int oldstat;
    m->cmdIdle = 1;
    m->dcReset = 0;
    oldstat = DIntr();
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 | 0x10000;
    *(volatile unsigned int *)0x1000B000 = 0;
    *(volatile unsigned int *)0x1000B400 = 0;
    *(volatile unsigned int *)0x1000D400 = 0;
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 & 0xFFFEFFFFU;
    if (oldstat != 0) EIntr();
    *(volatile unsigned int *)0x1000B020 = 0;
    *(volatile unsigned int *)0x1000B420 = 0;
    *(volatile unsigned int *)0x1000D420 = 0;
    *(volatile unsigned int *)0x10002010 = 0x40000000;
    sceIpuSync(0, 0);
}

__attribute__((section(".text._clearOnce")))
void _clearOnce(MpegDec *m) {
    int mode;
    *(volatile unsigned int *)0x10002010 =
        (*(volatile unsigned int *)0x10002010 & 0xFF7FFFFFU) | 0x800000;
    mode = m->uncached_mode;
    if (mode == 0) {
        int spr = 0x70000000;
        /* casts, here and below: scratchpad addresses */
        m->pred = (void *)0x70003600;
        m->mc[0].refBuf = spr;
        m->mc[0].residual = (void *)0x70001800; /* cast: scratchpad */
        m->mc[1].refBuf = 0x70001B00;
        m->mc[1].residual = (void *)0x70003300; /* cast: scratchpad */
        m->mcSet = 0;
        return;
    }
    if (mode == 1) {
        m->pred = m->predBuf;
        /* casts, here and below: the buffer's uncached accelerated address */
        m->mc[0].residual =
            (void *)((((unsigned int)(m->mcBuf[0])) & 0x0FFFFFFFU) | 0x30000000U);
        m->mc[1].residual =
            /* casts: as for mc[0] */
            (void *)((((unsigned int)(m->mcBuf[1])) & 0x0FFFFFFFU) | 0x30000000U);
        m->mc[0].refBuf = 0;
        m->mc[1].refBuf = 0;
        m->mcSet = 0;
        return;
    }
    _sceMpegError(m, D_0045E400);
}

__attribute__((section(".text._dualPrimeVector")))
void _dualPrimeVector(MpegDec *dec, int DMV[][2], int *dmvector, int mvx, int mvy) {
    if (dec->picture_structure == MPEG_FRAME_PICTURE) {
        if (dec->top_field_first) {
            DMV[0][0] = ((mvx   + (mvx > 0)) >> 1) + dmvector[0];
            DMV[0][1] = ((mvy   + (mvy > 0)) >> 1) + dmvector[1] - 1;
            DMV[1][0] = ((3*mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[1][1] = ((3*mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        } else {
            DMV[0][0] = ((3*mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[0][1] = ((3*mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            DMV[1][0] = ((mvx   + (mvx > 0)) >> 1) + dmvector[0];
            DMV[1][1] = ((mvy   + (mvy > 0)) >> 1) + dmvector[1] + 1;
        }
    } else {
        DMV[0][0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
        DMV[0][1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1];
        if (dec->picture_structure == MPEG_TOP_FIELD)
            DMV[0][1]--;
        else
            DMV[0][1]++;
    }
}

__attribute__((section(".text.receiveDataFromIPU")))
void receiveDataFromIPU(unsigned int addr, int size) {
    int oldstat;
    oldstat = DIntr();
    if ((addr >> 28) == 7) {
        addr &= 0x0FFFFFFFU;
        addr |= 0x80000000U;
    } else {
        addr &= 0x0FFFFFFFU;
    }
    *(volatile unsigned int *)0x1000B010 = addr;
    *(volatile unsigned int *)0x1000B020 = size >> 4;
    *(volatile unsigned int *)0x1000B000 = 0x100;
    if (oldstat != 0) EIntr();
}
