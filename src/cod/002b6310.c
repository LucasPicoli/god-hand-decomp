/* cygnus-2.96 matched TU. */

#include "godhand/adxPly.h"
#include "godhand/ac3Hdr.h"
#include "godhand/sjFeedCtl.h"

extern void (*D_003FC7AC)(int, const char *);
extern int D_003FC7B0;
extern void NoOp_33E6A8(int a0);
extern void adxt_Stop(int a0);
extern int NoOp_33E6B0(void);
extern int *GetD003EC7E0_3452B0(int a0);
extern void Obj3290_Tramp_0033E6A8_9070(int a0);
extern int Obj3290_Tramp_0033E6B0_9088(void);

__attribute__((section(".text.func_003B9DE0")))
void func_003B9DE0(const char *msg) {
    void (*f)(int, const char *) = D_003FC7AC;
    if (f) {
        f(D_003FC7B0, msg);
    }
}

__attribute__((section(".text.func_00335CD8")))
void func_00335CD8(void) {}

__attribute__((section(".text.func_00335CE0")))
void func_00335CE0(void) {}

__attribute__((section(".text.ADXT_Stop")))
void ADXT_Stop(AdxPly *adxt) {
    NoOp_33E6A8((int)adxt);     /* casts: both take the handle as an int */
    adxt_Stop((int)adxt);
    NoOp_33E6B0();
}

__attribute__((section(".text.MWSFLIB_SetErrCode")))
int MWSFLIB_SetErrCode(int a0) {
    int *p = GetD003EC7E0_3452B0(a0);
    *(int *)((char *)p + 0x68) = a0;
    return a0;
}

#include "godhand/cNode.h"
#include "godhand/vu0.h"

__attribute__((section(".text.func_002B6310")))
cVec *func_002B6310(cVec *out, cNode *self) {
    VU0_LQC2(4, &self->trans, 0x0);
    VU0_SQC2(4, out, 0x0);
    return out;
}

__attribute__((section(".text.func_00328098")))
int func_00328098(ADXStm *stm)
{
    int r;
    Obj3290_Tramp_0033E6A8_9070((int)stm);  /* cast: it takes an int */
    r = func_003280D0(stm);
    Obj3290_Tramp_0033E6B0_9088();
    return r;
}

/* Read the AC-3 frame header at hdr, in either byte order, into feed. 0, or -1 after a message to
 * the error callback: no sync word, or a sample-rate or frame-size code out of range.
 * func_003B9DE0 has to be defined above it in this file: 2 words differ (of 71) otherwise. */
__attribute__((section(".text.func_003BA3D8")))
int func_003BA3D8(SjFeedCtl *feed, unsigned char *hdr)
{
    unsigned int fscod;      /* int: 1 word differs (of 71) */
    unsigned int frmsizecod; /* int: 1 word differs (of 71) */
    int off;                 /* hdr += 4 and hdr += 5 in the arms instead: 69 for 71 instructions */

    if (hdr[0] == AC3_SYNC_HI && hdr[1] == AC3_SYNC_LO) {
        feed->syncOrder = SJFEED_SYNC_0B77;
        off = 4;
    } else if (hdr[0] == AC3_SYNC_LO && hdr[1] == AC3_SYNC_HI) {
        feed->syncOrder = SJFEED_SYNC_770B;
        off = 5;
    } else {
        func_003B9DE0(D_00460978);
        return -1;
    }
    hdr += off;
    fscod = *hdr >> 6;
    if (fscod >= AC3_FSCOD_NUM) {
        func_003B9DE0(D_004609A8);
        return -1;
    }
    feed->sampleRate = D_003FC518[fscod];
    frmsizecod = *hdr & 0x3F;
    if (frmsizecod >= AC3_FRMSIZ_NUM) {
        func_003B9DE0(D_004609D8);
        return -1;
    }
    feed->bitRate = D_003FC528[frmsizecod];
    feed->step = D_003FC5C8[fscod][frmsizecod] * 2;
    return 0;
}
