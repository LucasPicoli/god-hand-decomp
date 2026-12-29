/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/eeRegs.h"

extern void _waitIpuIdle(void *);
extern long long _sceMpegWaitIpuIdle64(void *);

__attribute__((section(".text.sceSifInitIopHeap")))
int sceSifInitIopHeap(void) {
    int r; int status; int i;
    for (;;) {
        r = sceSifBindRpc(D_007817C0, 0x80000003u, 0);
        if (r < 0) return -1;
        status = *(int *)((char *)D_007817C0 + 0x24);
        if (status != 0) { D_003FAEF4 = 0; break; }
        for (i = 0x100000; i != -1; i--) { }
    }
    return 0;
}

__attribute__((section(".text._sceMpegPeepBit")))
unsigned int _sceMpegPeepBit(void *a0, int n) {
    if (*(int *)((char *)a0 + 0x828) != 0 || *(int *)((char *)a0 + 0x84C) < n) {
        _waitIpuIdle(a0);
        IPU_CMD = 0x40000000;
        *(int *)((char *)a0 + 0x828) = 0;
        *(int *)((char *)a0 + 0x82C) = 0x40000000;
        *(int *)((char *)a0 + 0x848) = (int)_sceMpegWaitIpuIdle64(a0);
        *(int *)((char *)a0 + 0x84C) = 0x20;
    }
    return (unsigned int)*(int *)((char *)a0 + 0x848) >> (-n);
}
