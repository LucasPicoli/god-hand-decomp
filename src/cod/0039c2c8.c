/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/globals.h"
#include "godhand/sceMpeg.h"
#include "godhand/eetypes.h"

/* ee-2.9-991111 — SCE libmpeg 3.0.2, error.o :: _sceMpegErrorBdec */


__attribute__((section(".text._sceMpegErrorBdec")))
void _sceMpegErrorBdec(void *m)
{
    MpegCbData cb;
    int oldstat;

    _sceMpegError(m, D_0045E610);
    cb.type = 2;
    _sceMpegDispatchMpegCallback(*(void **)((char *)m + 0x868), &cb.type);
    *(volatile u_int *)0x10002010 = 0x40000000;
    cb.type = 3;
    _sceMpegDispatchMpegCallback(*(void **)((char *)m + 0x868), &cb.type);
    oldstat = DIntr();
    *(volatile u_int *)0x1000F590 = *(volatile u_int *)0x1000F520 | 0x10000;
    *(volatile u_int *)0x1000B000 = 0;
    *(volatile u_int *)0x1000F590 = *(volatile u_int *)0x1000F520 & 0xFFFEFFFF;
    if (oldstat)
        EIntr();
    *(volatile u_int *)0x1000B020 = 0;
}
