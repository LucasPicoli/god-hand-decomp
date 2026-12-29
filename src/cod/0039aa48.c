/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/globals.h"
#include "godhand/sceMpeg.h"
#include "godhand/timerCounter.h"

extern int CreateSema();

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

typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    int attr;
    int option;
} SemaParam;

__attribute__((section(".text._sceFsSemInit")))
void _sceFsSemInit(void) {
    SemaParam s;
    if (D_003FAEE4 == -1) {
        s.max_count = s.init_count = 1;
        s.option = (int)&D_00460108;
        D_003FAEE4 = CreateSema(&s);
    }
}

__attribute__((section(".text.func_003BA9F0")))
void func_003BA9F0(int a0) {
    int r = DIntr();
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 | 0x10000;
    *(volatile unsigned int *)0x1000B400 = a0;
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 & 0xFFFEFFFF;
    if (r != 0) {
        EIntr();
    }
}

__attribute__((section(".text.func_003BAD08")))
void func_003BAD08(int a0) {
    int r = DIntr();
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 | 0x10000;
    *(volatile unsigned int *)0x1000B400 = a0;
    *(volatile unsigned int *)0x1000F590 = *(volatile unsigned int *)0x1000F520 & 0xFFFEFFFF;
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
    v1 = *(volatile int *)0x10002010;
    *(volatile int *)0x10002010 = (v1 & 0xFF7FFFFF) | 0x800000;
    return 1;
}
