/* sn-2.95.3-136 matched TU. */

#include "godhand/cNode.h"
#include "godhand/cFxTrail.h"
#include "godhand/vu0.h"
#include "godhand/mtx.h"
#include "godhand/cObjBaseFn.h"

#define FXTRAIL_K60   0x3F80000080808080L   /* segment constant at 0x60 */
#define FXTRAIL_K68   1L
#define FXTRAIL_K0A8  2L

/* Set the trail up: take the segment count from the parameters (16 when it is zero or too large), build the segment records with a fading width and end weights from the direction flags, and set the life. */
__attribute__((section(".text.cFxTrail_setup")))
int cFxTrail_setup(cFxTrail *self, void *arg)
{
    cVec start;
    float m[16];
    cVec zero;
    int i;
    float wA, wB;
    espSpawn *prm;

    self->segNum = self->param->u.trail.segNum;
    if (!(self->segNum < FXTRAIL_SEG_MAX + 1 && self->segNum != 0)) {
        self->segNum = FXTRAIL_SEG_DEF;
    }
    /* (int): func_002EBD10 doesn't use its second argument. */
    if (func_002EBD10(self, (int)arg, self->segNum) == 0) {
        return 0;
    }
    start = StoreVecFromFieldB0_2B6160(self);
    for (i = 0; i < self->segNum; i++) {
        cVec_copy3(self->pts + i, &start);
        self->segA->head.rgbaq.ad.data = FXTRAIL_K60;
        self->segA->head.rgbaq.ad.addr = FXTRAIL_K68;
        self->segB->head.rgbaq.ad.data = FXTRAIL_K60;
        self->segB->head.rgbaq.ad.addr = FXTRAIL_K68;
        wA = 1.0f;
        if (self->flags & FXTRAIL_FLIP_A) {
            wA = -1.0f;
        }
        wB = 1.0f;
        if ((self->flags & FXTRAIL_FLIP_B) == 0) {
            wB = -1.0f;
        }
        self->segA->rec[i].st0.st.s = 0.0f;
        self->segA->rec[i].st0.st.t = wB * (float)i / (float)(self->segNum - 1) * self->width;
        self->segA->rec[i].st0.ad.addr = FXTRAIL_K0A8;
        self->segA->rec[i].st1.st.s = wA;
        self->segA->rec[i].st1.st.t = self->segA->rec[i].st0.st.t;
        self->segA->rec[i].st1.ad.addr = FXTRAIL_K0A8;
        self->segB->rec[i].st0.st.s = 0.0f;
        self->segB->rec[i].st0.st.t = self->segA->rec[i].st0.st.t;
        self->segB->rec[i].st0.ad.addr = FXTRAIL_K0A8;
        self->segB->rec[i].st1.st.s = wA;
        self->segB->rec[i].st1.st.t = self->segA->rec[i].st0.st.t;
        self->segB->rec[i].st1.ad.addr = FXTRAIL_K0A8;
    }
    MtxCopy(m, CallThenReturnPlusB0_002B6420_2B61B0(self));
    VU0_SQC2_VF0_MEM(&zero, 0);
    CopyVec3ToField30_147C40(m, &zero);
    prm = self->param;
    self->life = prm->u.trail.life + 1;
    if (prm->u.trail.fixedLife != 0) {
        self->flags2 |= FXTRAIL_LIFE_SET;
    }
    return 1;
}
