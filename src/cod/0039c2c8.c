/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/globals.h"
#include "godhand/sceMpeg.h"
#include "godhand/eeRegs.h"

/* ee-2.9-991111 — SCE libmpeg 3.0.2, error.o :: _sceMpegErrorBdec */

__attribute__((section(".text._sceMpegErrorBdec")))
void _sceMpegErrorBdec(void *m)
{
    MpegCbData cb;
    int oldstat;

    _sceMpegError(m, D_0045E610);
    cb.type = 2;
    _sceMpegDispatchMpegCallback(*(void **)((char *)m + 0x868), &cb.type);
    IPU_CTRL = IPU_CTRL_RST;
    cb.type = 3;
    _sceMpegDispatchMpegCallback(*(void **)((char *)m + 0x868), &cb.type);
    oldstat = DIntr();
    D_ENABLEW = D_ENABLER | 0x10000;
    D3_CHCR = 0;
    D_ENABLEW = D_ENABLER & 0xFFFEFFFF;
    if (oldstat)
        EIntr();
    D3_QWC = 0;
}
