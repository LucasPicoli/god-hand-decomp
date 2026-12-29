/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/sceMpeg.h"

/* ee-2.9-991111 — SCE libmpeg 3.0.2, mpc.o :: _slice0 */

#define D3_QWC   (*(volatile unsigned int *)0x1000B020)
#define D4_CHCR  (*(volatile unsigned int *)0x1000B400)
#define D4_QWC   (*(volatile unsigned int *)0x1000B420)
#define IPU_CTRL (*(volatile unsigned int *)0x10002010)
#define IPU_BP   (*(volatile unsigned int *)0x10002020)
#define IPU_TOP  (*(volatile long long *)0x10002030)

extern void _waitIpuIdle(void *s);
extern void _sceMpegStopIpuDma(void);
extern void _sceMpegErrorBdec(void *s);

__attribute__((section(".text._slice0")))
int _slice0(MpegDec *s, int nmb)
{
    int PMV[2][2][2];
    int p1[4];
    int p2[4];
    int mba;
    int ninc;
    int v48;
    int v4C;
    int v50;
    long long top;
    unsigned int bp;
    unsigned int k;
    unsigned int v;
    int r;
    int ok;
    int res;
    int rc;

    mba = 0;
    ninc = 0;
    r = _sceMpegSliceA0(s, nmb, &mba, &ninc, PMV);
    if (r != 0)
        return r;
    s->fault = 0;
    for (;;) {
        if (mba >= nmb)
            return 0;
        ok = 1;
        s->mc[s->mcSet].skipped = 0;
        _waitIpuIdle(s);
        while (D3_QWC != 0 && (IPU_CTRL & 0x4000) == 0) {

                if (D4_QWC == 0 && (D4_CHCR & 0x100) == 0)
                    _sceMpegDispatchMpegCbNodata(s->mp);
                if (s->abort != 0) {
                    _sceMpegStopIpuDma();
                    res = 0;
                    goto skip;
                }

        }
        bp = IPU_BP;
        top = IPU_TOP;
        s->bits = (int)top; /* cast: the low word of IPU_TOP */
        if (top < 0) {
            k = bp & 0x1F;
            if (k != 0)
                v = 0x20 - k;
            else
                v = 0;
        } else {
            v = 0x20;
        }
        s->bitCount = v;
        if ((IPU_CTRL & 0x4000) != 0) {
            _sceMpegErrorBdec(s);
            ok = 0;
        }
        res = ok;
    skip:
        if (res == 0) {
            if (s->abort == 0)
                rc = 2;
            else
                rc = 4;
            return rc;
        }
        if (ninc == 0) {
            if (_sceMpegPeepBit(s, 0x17) == 0 || s->fault != 0) {
                s->fault = 0;
                return 3;
            }
            ninc = _sceMpegMbAddressIncrement(s);
            if (s->fault != 0) {
                s->fault = 0;
                return 1;
            }
        }
        if (mba >= nmb) {
            _sceMpegError(s, D_0045E700);
            return 2;
        }
        if (ninc == 1) {
            if (_decMB0(s, &v48, &v4C, &v50, PMV, p1, p2) == 0) {
                s->fault = 0;
                return 1;
            }
        } else {
            if (_skipMB0(s, PMV, &v4C, p1, &v48) == 0) {
                s->fault = 0;
                return 2;
            }
        }
        if (_motionComp0(s, mba, ninc, v48, v4C, PMV, p1, p2) == 0) {
            s->fault = 0;
            return 2;
        }
        if (mba != 0)
            _doMC(s, s->mcSet ^ 1);
        mba = mba + 1;
        s->mcSet = s->mcSet ^ 1;
        ninc = ninc - 1;
    }
}
