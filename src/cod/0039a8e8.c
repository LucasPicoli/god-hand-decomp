/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/sceMpeg.h"
#include "godhand/eeRegs.h"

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
    D_ENABLEW = D_ENABLER | 0x10000;
    D3_CHCR = D3_CHCR & 0xFFFFFEFFU;
    D4_CHCR = D4_CHCR & 0xFFFFFEFFU;
    D_ENABLEW = D_ENABLER & 0xFFFEFFFFU;
    if (oldstat != 0) EIntr();
    D3_QWC = 0;
    D4_QWC = 0;
    sceIpuInit();
    return 1;
}

__attribute__((section(".text._sceMpegStopIpuDma")))
void _sceMpegStopIpuDma(void) {
    int oldstat;
    oldstat = DIntr();
    D_ENABLEW = D_ENABLER | 0x10000;
    D3_CHCR = 0;
    D4_CHCR = 0;
    D_ENABLEW = D_ENABLER & 0xFFFEFFFFU;
    if (oldstat != 0) EIntr();
    D3_QWC = 0;
    D4_QWC = 0;
    IPU_CTRL = IPU_CTRL_RST;
}

__attribute__((section(".text._sceMpegWaitIpuIdle64")))
long long _sceMpegWaitIpuIdle64(MpegDec *dec) {
    long long r;
    int cnt;
    unsigned int st;
    int cmd;
    int v;
    cnt = 0;
    /* cast: a read of IPU_CMD is 64 bits, the result with BUSY in bit 63 */
    r = *(volatile long long *)&IPU_CMD;
    if (r < 0) {
        if ((IPU_CTRL & IPU_CTRL_ECD) == 0) {
            do {
                st = IPU_BP;
                cmd = dec->cmd;
                v = (int)((((st & 0xFF00) >> 1) + ((st & 0x30000) >> 9)) - (st & 0x7F));
                if (cmd == 0x20000000 || cmd == 0x30000000 || cmd == 0x40000000) {
                    if ((unsigned int)v < 0x20) {
                        if (D4_QWC == 0) {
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
                r = *(volatile long long *)&IPU_CMD; /* cast: 64 bits, as above */
                if (r >= 0) break;
            } while ((IPU_CTRL & IPU_CTRL_ECD) == 0);
        }
    }
    dec->cmd = 0;
    return r;
}
