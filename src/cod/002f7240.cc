/* sn-2.95.3-136 matched TU. */
/* C++: its blocks reuse one stack slot, 0x10($sp): a colour (0x2F72B0), a part count (0x2F741C)
 * and a position (0x2F7560). As C, with the three in a union, it is 446 for 438 instructions. */
extern "C" {
#include "godhand/cNode.h"
#include "godhand/cFxTrail.h"
#include "godhand/gsPacket.h"
#include "godhand/cOmBase.h"
#include "godhand/vu0.h"
#include "godhand/mtx.h"
#include "godhand/cObjBaseFn.h"

/* (cOmBase *): the owner is a game object, of which FxTrailOwner names only what the draw reads. */
static inline cOmBase *trailOwner(cFxPartTrail *self)
{
    /* (cOmBase *): the owner starts with a cOmBase */
    return (cOmBase *)self->base.owner;
}

/* -1 when bit of the flags is set, else 1. The helper is our guess: with the test written out, 4
 * words differ (of 438). */
static inline float cFxTrail_flipSign(cFxTrail *self, unsigned int bit)
{
    float sign = 1.0f;

    if (self->flags & bit)
        sign = -1.0f;
    return sign;
}

/* Set a coloured, part-following wide trail up: take the trail colour as
   0..255 channels, copy the part binding from the parameters and resolve it on
   the owner, then build the wide segments with two point rows, fading the
   alpha to 0 along the trail, and set the life. */
__attribute__((section(".text.cFxPartTrail_setupWide")))
int cFxPartTrail_setupWide(cFxPartTrail *self, void *arg)
{
    FxTrailColor cl;
    int i;
    float wA, wB;
    unsigned char r, g, b;
    unsigned char a;
    float inv;
    int last;
    float *mp;
    cVec *zp;
    FxPartTrailParam *pp;
    cOmBase *owner;

    float k = 128.0f;
    float lo = 0.0f;
    float hi = 255.0f;

    self->base.flags2 |= FXTRAIL_TWO_ROWS | FXTRAIL_WIDE;
    {
        FxTrailColor c;

        c = self->base.color;
        c.r *= k;
        c.g *= k;
        c.b *= k;
        c.a *= k;
        cl = c;
        if (cl.r < lo) cl.r = lo;
        if (cl.g < lo) cl.g = lo;
        if (cl.b < lo) cl.b = lo;
        if (cl.a < lo) cl.a = lo;
        if (hi < cl.r) cl.r = hi;
        if (hi < cl.g) cl.g = hi;
        if (hi < cl.b) cl.b = hi;
        if (hi < cl.a) cl.a = hi;
        r = (int)cl.r;
        g = (int)cl.g;
        b = (int)cl.b;
        a = (int)cl.a;
    }
    /* (FxPartTrailParam *), here and below: the record's fields as a part-bound trail uses them. */
    self->part = ((FxPartTrailParam *)self->base.param)->part;
    self->partIdx = ((FxPartTrailParam *)self->base.param)->partIdx;
    if (self->part != 0) {
        int frame[3];   /* the part count is stored there (0x2F741C) */

        owner = trailOwner(self);
        if (owner == 0) goto fail;
        if (cOmBase_childAtIdx(owner, frame, self->partIdx) == 0) return 0;
        if (self->base.effFlags & FXTRAIL_EFF_LINKED) {
            if (cOmBase_childAtIdx(trailOwner(self), frame, self->partIdx)->link != 0) {
                cParts *link = cOmBase_childAtIdx(trailOwner(self), frame, self->partIdx)->link;

                /* The link points into the model's array of parts. */
                self->partIdx = link - cOmBase_childAt(trailOwner(self), frame, 0);
            }
        }
    }
    self->base.segNum = self->base.param->u.trail.segNum;
    if (!(self->base.segNum < FXTRAIL_SEG_MAX + 1 && self->base.segNum != 0)) {
        self->base.segNum = FXTRAIL_SEG_DEF;
    }
    if (func_002EBD10(self, (int)arg, self->base.segNum) == 0) {
    fail: /* the owner test shares this return */
        return 0;
    }
    pp = (FxPartTrailParam *)self->base.param;
    self->offset.x = pp->offset[0] * 0.01f;
    self->offset.y = pp->offset[1] * 0.01f;
    self->offset.z = pp->offset[2] * 0.01f;
    self->rate = 1.0f - pp->fadeIn;

    cVec start = StoreVecFromFieldB0_2B6160(self);
    cVec start2;
    float m[16];
    cVec zero;

    func_002F71A0(&start2, self, &self->offset);
    mp = m;
    zp = &zero;
    inv = 1.0f / (float)self->base.segNum;
    last = self->base.segNum - 1;
    for (i = 0; i < self->base.segNum; i++) {
        float alpha;

        cVec_copy3(self->base.pts + i, &start);
        cVec_copy3(self->base.pts2 + i, &start2);
        self->base.wideA->head.rgbaq.ad.data = GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, GS_Q_ONE);
        self->base.wideA->head.rgbaq.ad.addr = GS_RGBAQ;
        self->base.wideB->head.rgbaq.ad.data = GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, GS_Q_ONE);
        self->base.wideB->head.rgbaq.ad.addr = GS_RGBAQ;
        wA = cFxTrail_flipSign(&self->base, FXTRAIL_FLIP_A);
        wB = 1.0f;
        if ((self->base.flags & FXTRAIL_FLIP_B) == 0) {
            wB = -1.0f;
        }
        alpha = (float)a * (inv * (float)(last - i));
        self->base.wideA->rec[i].st0.st.s = 0.0f;
        self->base.wideA->rec[i].st0.st.t =
            /* (float): the segment's share of the length */
            wB * (float)i / (float)(self->base.segNum - 1) * self->base.width;
        self->base.wideA->rec[i].st0.ad.addr = GS_ST;
        self->base.wideA->rec[i].st1.st.s = wA;
        self->base.wideA->rec[i].st1.st.t = self->base.wideA->rec[i].st0.st.t;
        self->base.wideA->rec[i].st1.ad.addr = GS_ST;
        self->base.wideB->rec[i].st0.st.s = 0.0f;
        self->base.wideB->rec[i].st0.st.t = self->base.wideA->rec[i].st0.st.t;
        self->base.wideB->rec[i].st0.ad.addr = GS_ST;
        self->base.wideB->rec[i].st1.st.s = wA;
        self->base.wideB->rec[i].st1.st.t = self->base.wideA->rec[i].st0.st.t;
        self->base.wideB->rec[i].st1.ad.addr = GS_ST;
        self->base.wideA->rec[i].rgbaq0.ad.data = GS_SET_RGBAQ(r, g, b, alpha, GS_Q_ONE);
        self->base.wideA->rec[i].rgbaq0.ad.addr = GS_RGBAQ;
        self->base.wideA->rec[i].rgbaq1.ad.data = self->base.wideA->rec[i].rgbaq0.ad.data;
        self->base.wideA->rec[i].rgbaq1.ad.addr = GS_RGBAQ;
        self->base.wideB->rec[i].rgbaq0.ad.data = GS_SET_RGBAQ(r, g, b, alpha, GS_Q_ONE);
        self->base.wideB->rec[i].rgbaq0.ad.addr = GS_RGBAQ;
        self->base.wideB->rec[i].rgbaq1.ad.data = self->base.wideB->rec[i].rgbaq0.ad.data;
        self->base.wideB->rec[i].rgbaq1.ad.addr = GS_RGBAQ;
    }
    MtxCopy(mp, CallThenReturnPlusB0_002B6420_2B61B0(self));
    VU0_SQC2_VF0_MEM(&zero, 0);
    CopyVec3ToField30_147C40(mp, zp);
    self->base.life = self->base.param->u.trail.life + 1;
    if (self->part != 0 && trailOwner(self) == 0) {
        return 0;
    }
    return 1;
}

}
