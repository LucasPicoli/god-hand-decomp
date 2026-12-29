/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/sceMpeg.h"

extern void _sceMpegStopIpuDma(void);

__attribute__((section(".text.sceMpegGetPictureRAW8")))
int sceMpegGetPictureRAW8(sceMpeg *mp, unsigned int addr, int numMb) {
    MpegDec *dec;
    addr = (addr & 0x0FFFFFFFU) | 0x20000000U;
    dec = mp->sys;
    dec->maxMbs = numMb;
    dec->outBuf = addr;
    dec->csc = 0;
    dec->maxHeight = 0;
    dec->maxWidth = 0;
    return _getpic(mp);
}

__attribute__((section(".text.sceMpegInit")))
int sceMpegInit(void) {
    int oldstat;
    oldstat = DIntr();
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 | 0x10000;
    *(volatile unsigned int *)0x1000B000 = *(volatile unsigned int *)0x1000B000 & 0xFFFFFEFFU;
    *(volatile unsigned int *)0x1000B400 = *(volatile unsigned int *)0x1000B400 & 0xFFFFFEFFU;
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 & 0xFFFEFFFFU;
    if (oldstat != 0) EIntr();
    *(volatile unsigned int *)0x1000B020 = 0;
    *(volatile unsigned int *)0x1000B420 = 0;
    sceIpuInit();
    return 1;
}

__attribute__((section(".text._sceMpegStopIpuDma")))
void _sceMpegStopIpuDma(void) {
    int oldstat;
    oldstat = DIntr();
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 | 0x10000;
    *(volatile unsigned int *)0x1000B000 = 0;
    *(volatile unsigned int *)0x1000B400 = 0;
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 & 0xFFFEFFFFU;
    if (oldstat != 0) EIntr();
    *(volatile unsigned int *)0x1000B020 = 0;
    *(volatile unsigned int *)0x1000B420 = 0;
    *(volatile unsigned int *)0x10002010 = 0x40000000;
}

__attribute__((section(".text._sceMpegWaitIpuIdle64")))
long long _sceMpegWaitIpuIdle64(MpegDec *dec) {
    long long r;
    int cnt;
    unsigned int st;
    int cmd;
    int v;
    cnt = 0;
    r = *(volatile long long *)0x10002000;
    if (r < 0) {
        if ((*(volatile int *)0x10002010 & 0x4000) == 0) {
            do {
                st = *(volatile unsigned int *)0x10002020;
                cmd = dec->cmd;
                v = (int)((((st & 0xFF00) >> 1) + ((st & 0x30000) >> 9)) - (st & 0x7F));
                if (cmd == 0x20000000 || cmd == 0x30000000 || cmd == 0x40000000) {
                    if ((unsigned int)v < 0x20) {
                        if (*(volatile int *)0x1000B420 == 0) {
                            _sceMpegDispatchMpegCbNodata(dec->mp);
                            cnt = 0;
                            if (dec->abort != 0) goto stop;
                        }
                    }
                }
                if (cnt++ >= 0x1F5) {
                    _sceMpegDispatchMpegCbNodata(dec->mp);
                    cnt = 0;
                    if (dec->abort != 0) {
                    stop:
                        _sceMpegStopIpuDma();
                        break;
                    }
                }
                r = *(volatile long long *)0x10002000;
                if (r >= 0) break;
            } while ((*(volatile int *)0x10002010 & 0x4000) == 0);
        }
    }
    dec->cmd = 0;
    return r;
}
