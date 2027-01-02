/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/sif.h"
#include "godhand/eeRegs.h"

extern void __unpack_d(long long *, void *);
extern void _waitIpuIdle(void);
extern long long _sceMpegWaitIpuIdle64(void *);

struct P_31E978 { unsigned int cls; int sign; int exp; int pad; long long mant; };
__attribute__((section(".text.dptoli")))
int dptoli(long long a0) {
    long long aa; struct P_31E978 r; long long m; int v0, shift;
    aa = a0;
    __unpack_d(&aa, &r);
    if ((r.cls ^ 2) == 0) return 0;
    if (r.cls < 2) return 0;
    if ((r.cls ^ 4) != 0) {
        if (r.exp < 0) return 0;
        if (r.exp < 31) goto normal;
    }
    return r.sign ? (int)0x80000000 : 0x7FFFFFFF;
normal:
    shift = 0x3C - r.exp;
    m = r.mant;
    v0 = (int)((unsigned long long)m >> shift);
    return r.sign ? -v0 : v0;
}

__attribute__((section(".text._sceMpegFlushBuf")))
void _sceMpegFlushBuf(char *a0, unsigned int a1) {
    unsigned int v;
    _waitIpuIdle();
    v = a1 | 0x40000000;
    IPU_CMD = v;
    v = v & 0xF0000000;
    *(int *)(a0 + 0x82C) = v;
    if (v == 0x20000000) {
        *(int *)(a0 + 0x828) = 0;
    } else if (v == 0x30000000) {
        *(int *)(a0 + 0x828) = 0;
    } else if (v == 0x40000000) {
        *(int *)(a0 + 0x828) = 0;
    } else {
        *(int *)(a0 + 0x828) = 1;
    }
    *(int *)(a0 + 0x848) = (int)_sceMpegWaitIpuIdle64(a0);
    *(int *)(a0 + 0x84C) = 0x20;
}

__attribute__((section(".text._sceRpcGetPacket")))
sceSifRpcPkt *_sceRpcGetPacket(sceSifRpcState *s) {
    int count;
    int i;
    int cur;
    int newid;
    sceSifRpcPkt *e;

    DIntr();
    count = s->pktTableLen;
    e = s->pktTable;
    for (i = 0; i < count; i++) {
        if ((e->rec & 1) == 0) {
            e->rec = (i << 16) | 5;
            cur = s->pid;
            s->pid = cur + 1;
            if (cur + 1 == 1) {
                s->pid = cur + 2;
                newid = 1;
            } else {
                newid = cur + 1;
            }
            e->paddr = e;
            e->pid = newid;
            EIntr();
            return e;
        }
        e++;
    }
    EIntr();
    return 0;
}
