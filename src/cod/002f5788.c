/* sn-2.95.3-136 matched TU. */
#include "godhand/cFxTrail.h"
#include "godhand/cCamera.h"
#include "godhand/cNode.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/gsPacket.h"
#include "godhand/heapArena.h"
#include "godhand/mtx.h"
#include "godhand/rand.h"
#include "godhand/vu0.h"

#define RIBBON_PI     3.1415927f
#define RIBBON_RGBAQ  GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000)  /* grey, q = 1.0f */

/* Record i of a segment array. cast: the arrays are kept as char pointers, and each record starts
 * 0x40 bytes after the one before it, inside it. */
#define SEG(base, i)  ((FxTrailSeg *)((base) + ((i) << 6)))

/* n as a float, for the two steps below. Retail loads each factor after the conversion (0x2F58DC,
 * 0x2F5904) and the record pointer again after the first (0x2F58E8), as FPU_FROM_INT makes it; the
 * angles' conversions (0x2F5940) do neither. The helper is our guess: with the macro used directly
 * 10 words differ (of 283), with plain conversions 96. */
static __inline__ float intToFloat(int n)
{
    float f;

    FPU_FROM_INT(f, n);
    return f;
}

/* Sets a ribbon up: takes the segment count from its record (16 when it is zero or over
 * FXTRAIL_SEG_MAX), allocates its buffers, works out its motion settings, two of them random within
 * the record's ranges, puts every point at the node's position, fills in the segment records and
 * clears the translation of a copy of the node's matrix, which is not used. Returns 0 when an
 * allocation fails, else 1. */
__attribute__((section(".text.func_002F5788")))
int func_002F5788(cFxRibbon *self, int arg)
{
    cVec pos;
    float mtx[16];
    cVec zero;
    int i, j;   /* two counters: $a0 in the first loop (0x2F5814), $a1 in the second (0x2F59CC) */
    float s, t, v;

    self->base.segNum = self->base.param->u.ribbon.segNum;
    if (self->base.segNum > FXTRAIL_SEG_MAX || self->base.segNum == 0)
        self->base.segNum = FXTRAIL_SEG_DEF;
    if (func_002EBD10(self, arg, self->base.segNum) == 0)
        return 0;
    self->work = _MemoryAlloc(self->base.segNum * sizeof(cVec), 16, &D_00754240);
    if (self->work == 0)
        return 0;
    for (j = 0; j < self->base.segNum; j++)
        cVec_set4(&self->work[j], 0.0f, 0.0f, 0.0f, 1.0f);
    self->phase = func_0031D108(&self->base.seed) * RIBBON_PI;
    self->unk310 = self->base.param->ofsX;
    self->unk314 = self->base.param->ofsY;
    self->unk318 = 1.0f - self->base.param->unk144[0];
    self->unk300[0] = self->base.param->unk144[1];
    self->unk300[1] = self->base.param->unk144[2];
    self->unk300[2] = self->base.param->unk144[3];
    self->kind = self->base.param->u.ribbon.kind + 2;
    self->twist = intToFloat(self->base.param->u.ribbon.twist) * 0.03f;
    self->spread = intToFloat(self->base.param->u.ribbon.spread) * 0.01f;
    self->angle[0] = (self->base.param->u.ribbon.angle[0]
                      + self->base.param->u.ribbon.angleRand[0] * func_0031D108(&self->base.seed))
                     * RIBBON_PI * 0.0078125f;
    self->angle[1] = (self->base.param->u.ribbon.angle[1]
                      + self->base.param->u.ribbon.angleRand[1] * func_0031D108(&self->base.seed))
                     * RIBBON_PI * 0.0078125f;
    self->angle[0] = Adjust_theta(self->angle[0]);
    self->angle[1] = Adjust_theta(self->angle[1]);
    pos = StoreVecFromFieldB0_2B6160(self);
    for (i = 0; i < self->base.segNum; i++) {
        cVec_copy3(&self->base.pts[i], &pos);
        s = 1.0f;
        /* casts: segA and segB are char pointers, see SEG */
        ((FxTrailSeg *)self->base.segA)->k60 = RIBBON_RGBAQ;
        ((FxTrailSeg *)self->base.segA)->k68 = GS_RGBAQ;
        ((FxTrailSeg *)self->base.segB)->k60 = RIBBON_RGBAQ;
        ((FxTrailSeg *)self->base.segB)->k68 = GS_RGBAQ;
        if (self->base.flags & FXTRAIL_FLIP_A)
            s = -1.0f;
        t = 1.0f;
        if (self->base.flags & FXTRAIL_FLIP_B)
            t = -1.0f;
        v = t * i;
        SEG(self->base.segA, i)->a0 = 0;
        SEG(self->base.segA, i)->fade = v / (self->base.segNum - 1) * self->base.width;
        SEG(self->base.segA, i)->k0A8 = GS_ST;
        SEG(self->base.segA, i)->end0 = s;
        SEG(self->base.segA, i)->end1 = v / (self->base.segNum - 1) * self->base.width;
        SEG(self->base.segA, i)->kC8 = GS_ST;
        SEG(self->base.segB, i)->a0 = 0;
        SEG(self->base.segB, i)->fade = v / (self->base.segNum - 1) * self->base.width;
        SEG(self->base.segB, i)->k0A8 = GS_ST;
        SEG(self->base.segB, i)->end0 = s;
        SEG(self->base.segB, i)->end1 = v / (self->base.segNum - 1) * self->base.width;
        SEG(self->base.segB, i)->kC8 = GS_ST;
    }
    MtxCopy(mtx, CallThenReturnPlusB0_002B6420_2B61B0(self));
    VU0_SQC2_VF0_MEM(&zero, 0);
    CopyVec3ToField30_147C40(mtx, &zero);
    return 1;
}
