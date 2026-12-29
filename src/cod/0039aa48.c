/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/globals.h"
#include "godhand/sceMpeg.h"
#include "godhand/timerCounter.h"
#include "godhand/eeRegs.h"


/* iStartTimerCounter(a0) with interrupts disabled; its result. */
__attribute__((section(".text.StartTimerCounter")))
int StartTimerCounter(int a0) {
    int r1, r2;
    r1 = DIntr();
    r2 = iStartTimerCounter(a0);
    if (r1 != 0)
        EIntr();
    return r2;
}

__attribute__((section(".text._sceFsSemInit")))
void _sceFsSemInit(void) {
    struct SemaParam s;
    if (D_003FAEE4 == -1) {
        s.maxCount = s.initCount = 1;
        s.option = (int)&D_00460108;
        D_003FAEE4 = CreateSema(&s);
    }
}

__attribute__((section(".text.func_003BA9F0")))
void func_003BA9F0(int a0) {
    int r = DIntr();
    D_ENABLEW = D_ENABLER | 0x10000;
    D4_CHCR = a0;
    D_ENABLEW = D_ENABLER & 0xFFFEFFFF;
    if (r != 0) {
        EIntr();
    }
}

__attribute__((section(".text.func_003BAD08")))
void func_003BAD08(int a0) {
    int r = DIntr();
    D_ENABLEW = D_ENABLER | 0x10000;
    D4_CHCR = a0;
    D_ENABLEW = D_ENABLER & 0xFFFEFFFF;
    if (r != 0) {
        EIntr();
    }
}

__attribute__((section(".text.sceMpegReset")))
int sceMpegReset(sceMpeg *mp) {
    MpegDec *dec = mp->sys;
    int v1;
    dec->abort = 0;
    dec->seqEnd = 0;
    dec->seqFrameNum = 0;
    dec->state = 0;
    mp->frameCount = 0;
    dec->firstFrameNum = 0;
    dec->lastPts = -1;
    _clearEach(dec);
    dec->frameNum = 0;
    dec->is_mpeg2 = 0;
    v1 = IPU_CTRL;
    IPU_CTRL = (v1 & 0xFF7FFFFF) | 0x800000;
    return 1;
}
