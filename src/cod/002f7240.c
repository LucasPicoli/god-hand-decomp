/* sn-2.95.3-136 matched TU. */

/* cFxPartTrail_setupWide: cFxPartTrail setup for the two-row wide trail: colour, part lookup,
 * segment buffers and per-segment weights. */
/* sn-2.95.3-136 candidate. */
#include "godhand/cFxTrail.h"
#include "godhand/cOmBase.h"
#include "godhand/vu0.h"

extern void *StoreVecFromFieldB0_2B6160(cVec *dst, void *obj);

extern float *CallThenReturnPlusB0_002B6420_2B61B0(void *node);
extern void MtxCopy(void *dst, void *src);
extern void CopyVec3ToField30_147C40(float *a0, float *a1);

#define FXTRAIL_K60   0x3F80000080808080L   /* segment constant at 0x60 */
#define FXTRAIL_K68   1L
#define FXTRAIL_K0A8  2L
#define FXTRAIL_Q1    0x3F80000000000000L   /* q = 1.0 in a GS RGBAQ word */

/* One 0x60-apart record of the wide arrays (wideA, wideB), seen from its base. */
typedef struct FxTrailWideSeg {
    char unk00[0x60];
    long k60;                           /* 0x60 */
    long k68;                           /* 0x68 */
    char unk70[0x30];
    int a0;                             /* 0xA0 */
    float fade;                         /* 0xA4 */
    long k0A8;                          /* 0xA8 */
    long rgbaq0;                        /* 0xB0 */
    long kB8;                           /* 0xB8 */
    char unkC0[0x10];
    float end0;                         /* 0xD0 */
    float end1;                         /* 0xD4 */
    long kD8;                           /* 0xD8 */
    long rgbaq1;                        /* 0xE0 */
    long kE8;                           /* 0xE8 */
} FxTrailWideSeg;

#define WSEG(base, i)  ((FxTrailWideSeg *)((base) + off))

typedef struct FxPartLink { char unk[0x220]; } FxPartLink;

typedef struct FxPartTrailParam {
    char unk00[0x13C];
    float offset[3];                    /* 0x13C in centimetres */
    float fadeIn;                       /* 0x148 */
    char unk14C[0x20];
    int part;                           /* 0x16C nonzero: follow a part of the owner */
    int partIdx;                        /* 0x170 */
} FxPartTrailParam;

#define FXPT_NODE_FLAGS(t)  (*(unsigned int *)((char *)(t) + 0x104))
#define FXPT_NODE_LINKED    0x80
#define FXPT_OWNER(t)       (*(cOmBase **)((char *)(t) + 0x114))
#define FXPT_PTS2(t)        (*(cVec **)((char *)(t) + 0x2C0))
#define FXPT_OFFSET(t)      ((float *)((char *)(t) + 0x2F0))
#define FXPT_FADE(t)        (*(float *)((char *)(t) + 0x300))
#define FXPT_PART(t)        (*(int *)((char *)(t) + 0x304))
#define FXPT_PART_IDX(t)    (*(int *)((char *)(t) + 0x308))
#define CHILD_LINK(c)       (*(FxPartLink **)((char *)(c) + 0x14C))

static __inline__ unsigned char childOk(cOmBase *b, int *frame, int idx)
{
    int n;
    return (*frame = n = b->partNum, idx >= 0 && idx < n);
}

/* Child idx of b, or 0 when idx is out of range; the count goes to *frame. */
static __inline__ cOmBase *childAt(cOmBase *b, int *frame, int idx)
{
    return childOk(b, frame, idx) ? b->children[idx] : 0;
}

/* Set a coloured, part-following wide trail up: take the trail colour as
   0..255 channels, copy the part binding from the parameters and resolve it on
   the owner, then build the wide segments with two point rows, fading the
   alpha to 0 along the trail, and set the life. */
__attribute__((section(".text.cFxPartTrail_setupWide")))
int cFxPartTrail_setupWide(cFxTrail *self, void *arg)
{
    FxTrailColor cl;
    union {                             /* retail reuses one 16-byte slot for these three */
        FxTrailColor c;
        int frame[4];
        cVec start;
    } u;
    cVec start2;
    float m[16];
    cVec zero;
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

    self->flags2 |= FXTRAIL_TWO_ROWS | FXTRAIL_WIDE;
    {
        u.c = self->color;
        u.c.r *= k;
        u.c.g *= k;
        u.c.b *= k;
        u.c.a *= k;
        cl = u.c;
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
    FXPT_PART(self) = ((FxPartTrailParam *)self->param)->part;
    FXPT_PART_IDX(self) = ((FxPartTrailParam *)self->param)->partIdx;
    if (FXPT_PART(self) != 0) {
        owner = FXPT_OWNER(self);
        if (owner == 0) goto fail;
        if (childAt(owner, u.frame, FXPT_PART_IDX(self)) == 0) return 0;
        if (FXPT_NODE_FLAGS(self) & FXPT_NODE_LINKED) {
            if (CHILD_LINK(childAt(FXPT_OWNER(self), u.frame, FXPT_PART_IDX(self))) != 0) {
                FxPartLink *link =
                    CHILD_LINK(childAt(FXPT_OWNER(self), u.frame, FXPT_PART_IDX(self)));
                FXPT_PART_IDX(self) = link - (FxPartLink *)childAt(FXPT_OWNER(self), u.frame, 0);
            }
        }
    }
    self->segNum = self->param->segNum;
    if (!(self->segNum < FXTRAIL_SEG_MAX + 1 && self->segNum != 0)) {
        self->segNum = FXTRAIL_SEG_DEF;
    }
    if (func_002EBD10(self, (int)arg, self->segNum) == 0) {
    fail: /* the owner test shares this return */
        return 0;
    }
    pp = (FxPartTrailParam *)self->param;
    FXPT_OFFSET(self)[0] = pp->offset[0] * 0.01f;
    FXPT_OFFSET(self)[1] = pp->offset[1] * 0.01f;
    FXPT_OFFSET(self)[2] = pp->offset[2] * 0.01f;
    FXPT_FADE(self) = 1.0f - pp->fadeIn;
    {
        StoreVecFromFieldB0_2B6160(&u.start, self);
        func_002F71A0(&start2, self, FXPT_OFFSET(self));
        mp = m;
        zp = &zero;
        inv = 1.0f / (float)self->segNum;
        last = self->segNum - 1;
        for (i = 0; i < self->segNum; i++) {
            float alpha;
            int off;

            cVec_copy3(self->pts + i, &u.start);
            cVec_copy3(FXPT_PTS2(self) + i, &start2);
            ((FxTrailWideSeg *)self->wideA)->k60 = FXTRAIL_K60;
            ((FxTrailWideSeg *)self->wideA)->k68 = FXTRAIL_K68;
            ((FxTrailWideSeg *)self->wideB)->k60 = FXTRAIL_K60;
            ((FxTrailWideSeg *)self->wideB)->k68 = FXTRAIL_K68;
            {
                int flipA =
                    FXTRAIL_FLIP_A; /* in a local: the inline mask ties the and result to a0 */
                wA = 1.0f;
                if (self->flags & flipA) {
                    wA = -1.0f;
                }
            }
            wB = 1.0f;
            if ((self->flags & FXTRAIL_FLIP_B) == 0) {
                wB = -1.0f;
            }
            off = i * 0x60;
            alpha = (float)a * (inv * (float)(last - i));
            WSEG(self->wideA, i)->a0 = 0;
            WSEG(self->wideA, i)->fade = wB * (float)i / (float)(self->segNum - 1) * self->width;
            WSEG(self->wideA, i)->k0A8 = FXTRAIL_K0A8;
            WSEG(self->wideA, i)->end0 = wA;
            WSEG(self->wideA, i)->end1 = WSEG(self->wideA, i)->fade;
            WSEG(self->wideA, i)->kD8 = FXTRAIL_K0A8;
            WSEG(self->wideB, i)->a0 = 0;
            WSEG(self->wideB, i)->fade = WSEG(self->wideA, i)->fade;
            WSEG(self->wideB, i)->k0A8 = FXTRAIL_K0A8;
            WSEG(self->wideB, i)->end0 = wA;
            WSEG(self->wideB, i)->end1 = WSEG(self->wideA, i)->fade;
            WSEG(self->wideB, i)->kD8 = FXTRAIL_K0A8;
            WSEG(self->wideA, i)->rgbaq0 = (long)r | ((long)g << 8) | ((long)b << 16)
                                         | ((unsigned long)alpha << 24) | FXTRAIL_Q1;
            WSEG(self->wideA, i)->kB8 = FXTRAIL_K68;
            WSEG(self->wideA, i)->rgbaq1 = WSEG(self->wideA, i)->rgbaq0;
            WSEG(self->wideA, i)->kE8 = FXTRAIL_K68;
            WSEG(self->wideB, i)->rgbaq0 = (long)r | ((long)g << 8) | ((long)b << 16)
                                         | ((unsigned long)alpha << 24) | FXTRAIL_Q1;
            WSEG(self->wideB, i)->kB8 = FXTRAIL_K68;
            WSEG(self->wideB, i)->rgbaq1 = WSEG(self->wideB, i)->rgbaq0;
            WSEG(self->wideB, i)->kE8 = FXTRAIL_K68;
        }
    }
    MtxCopy(mp, CallThenReturnPlusB0_002B6420_2B61B0(self));
    VU0_SQC2_VF0_MEM(&zero, 0);
    CopyVec3ToField30_147C40(mp, (float *)zp);
    self->life = self->param->life + 1;
    if (FXPT_PART(self) != 0 && FXPT_OWNER(self) == 0) {
        return 0;
    }
    return 1;
}
