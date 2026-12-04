/* SN ProDG ee-gcc 2.95.3 TU. The C body is a near match behind NON_MATCHING. */
/* src/cod/002ec398.c - func_002EC398, the draw of a cFxTrail.
 *
 * Builds one GS packet for the ribbon and queues it (func_002FF748). The
 * trail is skipped when it is hidden, or when its owner is hidden and the
 * trail does not carry its own fade. A trail whose life is not 1 goes to
 * func_002EDF70.
 *
 * drawA and drawB are the same steps for the two vertex record sizes (0x60
 * bytes with FXTRAIL_WIDE, 0x40 without):
 *   1. The packet head: frame, test, texture and alpha registers, and the
 *      trail colour scaled to 0..255 and faded by the owner or by fadePos.
 *   2. Per segment, two vertices. The first is the point moved to one side by
 *      the width, the second the point on the other side (or the point from
 *      pts2). Each is projected to the screen and marked as a strip restart
 *      when it or one of the two vertices before it lies off screen.
 *   3. Texture coordinates from the current cell of the texture sheet.
 *
 * Status: 1,479 of retail's 1,729 instruction words (85.5 %) when the body is
 * assembled by the SN assembler, which adds the nops retail has after mtc1.
 * What differs:
 *   - in the segment loop of drawA the pointers to rB0, rC0 and p sit in
 *     $s3, $s4, $s5 where retail has rC0 $s3, p $s4, rB0 $s5, and the second
 *     assignment of iv is one instruction retail does not have;
 *   - drawB's locals: retail has mtx at 0x10 and scl at 0x50 of the frame,
 *     this body has drawA's layout (0x20, 0x10);
 *   - 17 of the two-nop pads the hazard rule puts before div.s are not in
 *     retail, and retail loads 255.0 again inside drawB's alpha block.
 */
#include "include_asm.h"
#include "godhand/cVec.h"
#include "godhand/gameWork.h"
#include "godhand/cCamera.h"
#include "godhand/cCamManager.h"
#include "godhand/gsPacket.h"
#include "godhand/cFxTrail.h"

#ifdef NON_MATCHING
#define PK64(p, off)  (*(long *)((char *)(p) + (off)))
#define PK32(p, off)  (*(int *)((char *)(p) + (off)))
#define PKF(p, off)   (*(float *)((char *)(p) + (off)))
#define RGBAQ(r, g, b, a) \
    ((long)((int)(r) & 0xFF) | ((long)((int)(g) & 0xFF) << 8) | ((long)((int)(b) & 0xFF) << 16) \
     | ((long)((int)(a) & 0xFF) << 24) | ((long)0x3F800000 << 32))

/* One texture's GS state, one copy per packet buffer. */
typedef struct TexBuf {
    long buf[2];
} TexBuf;
extern TexBuf D_004A4128[];
extern char D_004664A0[];

extern void func_002EDF70(cFxTrail *self);
extern int func_00307118(void *p);
extern void func_003002B0(cFxTrail *self, void *pk);
extern int func_00151398(void *mgr, int arg, int lod);
extern long func_00151368(void *mgr, int id);
extern void MtxCopy(void *dst, void *src);
extern void *CopyVec16From20_B62E0(void *dst, void *self);
extern float Tramp_001F7DF8_00101E28(void *v);
extern void sceVu0ApplyMatrix(void *v0, void *m, void *v1);
extern void sceVu0DivVector(void *v0, void *v1, float q);
extern void sceVu0FTOI4Vector(void *v0, void *v1);
extern void sceVu0OuterProduct(void *v0, void *v1, void *v2);
extern void sceVu0Normalize(void *v0, void *v1);
extern void sceVu0ScaleVector(void *v0, void *v1, float s);
extern void func_002D5080(void *tex, int *w, int *h);
extern void func_002FF748(cFxTrail *self, int depth, void *pk, int arg);

/* Retail keeps the D_007474A0 base in a register. */
static inline GameWork *game(void)
{
    return &D_007474A0;
}

/* sceVu0UnitMatrix, inlined: m = the identity. */
static inline void unitMatrix(float (*m)[4])
{
    VU0_VMOVE_XYZW(4, 0);
    VU0_VMR32_XYZW(5, 4);
    VU0_VMR32_XYZW(6, 5);
    VU0_VMR32_XYZW(7, 6);
    VU0_SQC2(4, m, 0x30);
    VU0_SQC2(5, m, 0x20);
    VU0_SQC2(6, m, 0x10);
    VU0_SQC2(7, m, 0x0);
}

static inline FxTrailColor colorScale(FxTrailColor c, float k)
{
    c.r *= k;
    c.g *= k;
    c.b *= k;
    c.a *= k;
    return c;
}

static inline int linkOn(cFxTrail *self)
{
    FxTrailLink *q = self->link;
    if (q) {
        if (q->owner->flags >= 0) {
            if (func_00307118(q) == 1)
                return 1;
        } else {
            self->link = 0;
        }
    }
    return 0;
}

static inline void drawA(cFxTrail *self, float fade)
{
    FxTrailColor col;
    int texId, useMtx, depth;
    float w, step;
    float lo, hi;
    int i, flag, off, n, sz0, sz1;
    char *pk, *g, *s;

    n = self->segNum * 0x60;
    sz1 = n + 0x30;
    sz0 = n + 0xC0;
    if (game()->frame & 1)
        pk = self->wideA;
    else
        pk = self->wideB;
    {
        unsigned int qw = ((unsigned int)sz0 >> 4) - 1;
        PK32(pk, 8) = 0;
        PK64(pk, 0) = (unsigned long)(unsigned int)(qw | 0x10000000);
        g = pk + 0x10;
        PK32(pk, 0xC) = qw | 0x50000000;
    }
    PK64(pk, 0x10) = (0x8172L << 45) | 0x8007;
    PK32(g, 8) = 0xE;
    PK32(g, 0xC) = 0;
    if (self->flags & 0x1000)
        PK64(g, 0x10) = 0x3000D;
    else
        PK64(g, 0x10) = 0x5000D;
    PK64(g, 0x18) = 0x47;
    func_003002B0(self, g + 0x20);
    PK64(g, 0x30) = 0;
    PK64(g, 0x38) = 8;
    texId = func_00151398(D_004664A0, self->texArg, (self->lod >= 3) ? 2 : 1);
    PK64(g, 0x40) = func_00151368(D_004664A0, texId);
    PK64(g, 0x48) = 6;
    if (self->param->flags & 0x1000)
        PK64(g, 0x70) = ((long)(D_003C1180 / 64) << 16) | 0x70;
    else
        PK64(g, 0x70) = ((long)(D_003C1180 / 64) << 16) | (0xFF00L << 48) | 0x70;
    PK64(g, 0x78) = 0x4C;
    col = colorScale(self->color, 128.0f);
    lo = 0.0f;
    hi = 255.0f;
    if (col.r < lo) col.r = lo;
    if (col.g < lo) col.g = lo;
    if (col.b < lo) col.b = lo;
    if (col.a < lo) col.a = lo;
    if (col.r > hi) col.r = hi;
    if (col.g > hi) col.g = hi;
    if (col.b > hi) col.b = hi;
    if (col.a > hi) col.a = hi;
    if (self->owner && !((FxTrailFlagBits *)&self->flags)->noOwnerAlpha) {
        FxTrailOwner *o = self->owner;
        col.a *= o->alpha * ((float)o->fadeA / 255.0f) * ((float)o->fadeB / 255.0f)
               * ((float)o->fadeC / 255.0f);
    } else {
        col.a *= fade;
    }
    PK64(g, 0x50) = RGBAQ(col.r, col.g, col.b, col.a);
    PK64(g, 0x58) = 1;
    s = pk + 0x90;
    {
        unsigned int zt = self->flags & FXTRAIL_NO_ZTEST;
        /* flag holds this bit first so its constant start value below is not its first assignment. */
        flag = zt == 0;
        PK64(g, 0x60) = 0x0A0000F8 | ((unsigned long)flag << 32);
    }
    PK64(g, 0x68) = 0x4E;
    PK64(pk, 0x90) = (unsigned long)(unsigned int)((((unsigned int)sz1 >> 4) - 1) | 0x8000)
                   | (0x8172L << 45);
    PK32(s, 8) = 0xE;
    PK32(s, 0xC) = 0;
    {
        unsigned int mt = self->flags & FXTRAIL_USE_CAMERA;
        do { useMtx = mt != 0; } while (0);
    }
    {
    float mtx[4][4];
    cVec scl;
    cVec cam, side, up, fwd, p, rB0, rC0, rD0, rE0;
    cVec *pp, *pb, *pc, *pcam;
    int texW, texH;

    {
        float (*m)[4] = mtx;

        if (useMtx) {
            MtxCopy(m, D_005CAFF0);
        } else {
            unitMatrix(m);
            m[3][0] = (float)(0x800 - D_003C1180 / 2);
            m[3][1] = (float)(0x800 - D_003C118C / 2);
        }
    }
    CopyVec16From20_B62E0(&scl, self);
    VU0_LQC2_SQC2_MEM(4, &cam, &D_005CAFF0->eye);
    CVEC_ZERO(side);
    CVEC_ZERO(up);
    CVEC_ZERO(fwd);
    w = scl.y;
    step = (scl.x - w) / (float)self->segNum;
    if (self->flags2 & 2)
        do { step += step; } while (0);
    if (!useMtx) {
        up.x = 0.0f;
        up.z = 1.0f;
        up.y = 0.0f;
    }
    VU0_LQC2_SQC2_MEM(4, &p, self->pts);
    pp = &p;
    pb = &rB0;
    if (self->lift != 0.0f) {
        float len;
        cVec *pr, *pd;
        {
            cVec *a_ = pp;
            cVec *b_ = &D_005CAFF0->eye;
            cVec *r_ = &rC0;
            VU0_ZERO_VSUB_XYZ_MEM(&rC0, 0, a_, b_);
            VU0_LQC2(4, r_, 0);
            VU0_SQC2_MEM(4, &rB0, 0);
            pr = r_;
        }
        pd = &rD0;
        CVEC_ZERO(rE0);
        len = Tramp_001F7DF8_00101E28(pb);
        if (len > 0.0f) {
            float inv = 1.0f / len;
            rE0.x = rB0.x * inv;
            rE0.y = rB0.y * inv;
            rE0.z = rB0.z * inv;
            rE0.w = rB0.w;
        }
        VU0_LQC2(4, &rE0, 0);
        VU0_SQC2_MEM(4, &rD0, 0);
        VU0_LQC2(4, pd, 0);
        VU0_SQC2_MEM(4, &rE0, 0);
        VU0_VSCALE_XYZ_MEM(&rE0, 0, self->lift);
        VU0_LQC2(4, &rE0, 0);
        VU0_SQC2_MEM(4, &rC0, 0);
        VU0_VADD_XYZ_IP(&p, 0, pr);
    }
    sceVu0ApplyMatrix(pb, mtx, pp);
    {
        float z = rB0.w;
        if (z < 1.0f)
            z = 1.0f;
        depth = (int)z;
    }
    flag = 6;
    i = 0;
    depth += 50;
    if (self->segNum > 0) {
        int *iv, *ik;
        pc = &rC0;
        pcam = &cam;
        s = pk + 0x90;
        off = 0;
        do {
            unsigned int f2;
            int sx, sy, h;
            cVec *base = self->pts;
            cVec *cur = (cVec *)((char *)base + off);
            VU0_LQC2_SQC2_MEM(4, &p, cur);
            /* iv is set here and again below so it stays a register set at the loop top. */
            iv = (int *)&rC0;
            ik = iv;
            f2 = self->flags2;
            if (!(f2 & FXTRAIL_TWO_ROWS)) {
                if (i == 0) {
                    cVec *a_ = base + 1;
                    cVec *b_ = base;
                    VU0_ZERO_VSUB_XYZ_MEM(&rC0, 0, a_, b_);
                    VU0_LQC2(4, pc, 0);
                    VU0_SQC2_MEM(4, &rB0, 0);
                    fwd.x = rB0.x;
                    fwd.y = rB0.y;
                    fwd.z = rB0.z;
                    w = scl.y;
                } else {
                    cVec *a_ = cur;
                    cVec *b_ = cur - 1;
                    VU0_ZERO_VSUB_XYZ_MEM(&rC0, 0, a_, b_);
                    VU0_LQC2(4, pc, 0);
                    VU0_SQC2_MEM(4, &rB0, 0);
                    fwd.x = rB0.x;
                    fwd.y = rB0.y;
                    fwd.z = rB0.z;
                    if ((f2 & 2) && i >= self->segNum / 2) {
                        w -= step;
                        if (w < 0.0f)
                            w = 0.0f;
                    } else {
                        w += step;
                    }
                }
                iv = ik;
                if (useMtx) {
                    cVec *a_ = pp;
                    cVec *b_ = pcam;
                    VU0_ZERO_VSUB_XYZ_MEM(&rC0, 0, a_, b_);
                    VU0_LQC2(4, iv, 0);
                    VU0_SQC2_MEM(4, &rB0, 0);
                    up.x = rB0.x;
                    up.y = rB0.y;
                    up.z = rB0.z;
                }
                sceVu0OuterProduct(&side, &up, &fwd);
                sceVu0Normalize(&side, &side);
                sceVu0ScaleVector(&side, &side, w);
                p.x -= side.x;
                p.y -= side.y;
                p.z -= side.z;
            }
            sceVu0ApplyMatrix(pb, mtx, pp);
            sceVu0DivVector(pb, pb, rB0.w);
            sceVu0FTOI4Vector(iv, pb);
            if (((int *)&rC0)[2] < 0 || (sx = ((int *)&rC0)[0] >> 4, sy = ((int *)&rC0)[1] >> 4, h = D_003C1180 / 2, sx < 0x400 - h || D_003C1180 - h + 0xC00 < sx || sy < D_00586B80 - 0x400 || D_00586B80 + D_003C118C + 0x400 < sy))
                flag |= 1;
            PK64(s, 0x30) = (long)((int *)&rC0)[0] | ((long)((int *)&rC0)[1] << 16) | (((long)((int *)&rC0)[2] >> 4) << 32);
            if (flag & 7)
                PK64(s, 0x38) = 0xD;
            else
                PK64(s, 0x38) = 5;
            flag = (flag << 1) & 0xFF;
            if (self->flags2 & FXTRAIL_TWO_ROWS) {
                cVec *q2 = (cVec *)((char *)self->pts2 + off);
                if (pp != q2) {
                    p.x = q2->x;
                    p.y = q2->y;
                    p.z = q2->z;
                }
            } else {
                cVec *q2 = (cVec *)((char *)self->pts + off);
                if (pp != q2) {
                    p.x = q2->x;
                    p.y = q2->y;
                    p.z = q2->z;
                }
                p.x += side.x;
                p.y += side.y;
                p.z += side.z;
            }
            sceVu0ApplyMatrix(pb, mtx, pp);
            sceVu0DivVector(pb, pb, rB0.w);
            sceVu0FTOI4Vector(iv, pb);
            if (((int *)&rC0)[2] < 0 || (sx = ((int *)&rC0)[0] >> 4, sy = ((int *)&rC0)[1] >> 4, h = D_003C1180 / 2, sx < 0x400 - h || D_003C1180 - h + 0xC00 < sx || sy < D_00586B80 - 0x400 || D_00586B80 + D_003C118C + 0x400 < sy))
                flag |= 1;
            PK64(s, 0x60) = (long)((int *)&rC0)[0] | ((long)((int *)&rC0)[1] << 16) | (((long)((int *)&rC0)[2] >> 4) << 32);
            if (flag & 7)
                PK64(s, 0x68) = 0xD;
            else
                PK64(s, 0x68) = 5;
            do { i++; } while (0);
            off += 0x10;
            flag = (flag << 1) & 0xFE;
            s += 0x60;
        } while (i < self->segNum);
    }
    if (self->flags2 & FXTRAIL_TEXTURED) {
        float du, dv, u0, v0, vb;
        unsigned int fl;
        int k;
        char *t;
        func_002D5080(&D_004A4128[texId].buf[game()->frame & 1], &texW, &texH);
        du = (float)(texW / self->cols) / (float)texW;
        fl = self->flags;
        dv = (float)(texH / self->rows) / (float)texH;
        u0 = (float)(self->frame % self->cols) * du;
        vb = self->vOfs * dv;
        v0 = (float)(self->frame / self->cols) * dv;
        if (fl & FXTRAIL_FLIP_A) {
            u0 += du;
            du = -du;
        }
        if (fl & FXTRAIL_FLIP_B) {
            v0 += dv;
            dv = -dv;
        }
        for (k = 0, t = pk; k < self->segNum; k++, t += 0x60) {
            float v;
            PKF(t, 0xA0) = u0;
            PKF(t, 0xD0) = u0 + du;
            v = vb + v0 + dv * (float)k / (float)(self->segNum - 1) * self->width;
            PK64(t, 0xA8) = 2;
            PK64(t, 0xD8) = 2;
            PKF(t, 0xA4) = v;
            PKF(t, 0xD4) = v;
        }
    }
    {
        char *e = pk + self->segNum * 0x60 + 0xA0;
        PK64(e, 0) = 0x0A0000F8;
        PK64(e, 8) = 0x4E;
        PK64(e, 0x10) = ((long)(D_003C1180 / 64) << 16) | 0x70;
        PK64(e, 0x18) = 0x4C;
        func_002FF748(self, depth, pk, 0);
    }
    }
}

static inline void drawB(cFxTrail *self, float fade)
{
    FxTrailColor col;
    int texId, useMtx, depth;
    float w, step;
    float lo, hi;
    int i, flag, off, n, sz0, sz1;
    char *pk, *g, *s;

    n = self->segNum << 6;
    sz1 = n + 0x30;
    sz0 = n + 0xC0;
    if (game()->frame & 1)
        pk = self->segA;
    else
        pk = self->segB;
    {
        unsigned int qw = ((unsigned int)sz0 >> 4) - 1;
        PK32(pk, 8) = 0;
        PK64(pk, 0) = (unsigned long)(unsigned int)(qw | 0x10000000);
        g = pk + 0x10;
        PK32(pk, 0xC) = qw | 0x50000000;
    }
    PK64(pk, 0x10) = (0x8152L << 45) | 0x8007;
    PK32(g, 8) = 0xE;
    PK32(g, 0xC) = 0;
    if (self->flags & 0x1000)
        PK64(g, 0x10) = 0x3000D;
    else
        PK64(g, 0x10) = 0x5000D;
    PK64(g, 0x18) = 0x47;
    func_003002B0(self, g + 0x20);
    PK64(g, 0x30) = 0;
    PK64(g, 0x38) = 8;
    texId = func_00151398(D_004664A0, self->texArg, (self->lod >= 3) ? 2 : 1);
    PK64(g, 0x40) = func_00151368(D_004664A0, texId);
    PK64(g, 0x48) = 6;
    if (self->param->flags & 0x1000)
        PK64(g, 0x70) = ((long)(D_003C1180 / 64) << 16) | 0x70;
    else
        PK64(g, 0x70) = ((long)(D_003C1180 / 64) << 16) | (0xFF00L << 48) | 0x70;
    PK64(g, 0x78) = 0x4C;
    col = colorScale(self->color, 128.0f);
    lo = 0.0f;
    hi = 255.0f;
    if (col.r < lo) col.r = lo;
    if (col.g < lo) col.g = lo;
    if (col.b < lo) col.b = lo;
    if (col.a < lo) col.a = lo;
    if (col.r > hi) col.r = hi;
    if (col.g > hi) col.g = hi;
    if (col.b > hi) col.b = hi;
    if (col.a > hi) col.a = hi;
    if (self->owner && !((FxTrailFlagBits *)&self->flags)->noOwnerAlpha) {
        FxTrailOwner *o = self->owner;
        if (o->flags & 2)
            col.a = 0.0f;
        else
        col.a *= o->alpha * ((float)o->fadeA / 255.0f) * ((float)o->fadeB / 255.0f)
               * ((float)o->fadeC / 255.0f);
    } else {
        col.a *= fade;
    }
    PK64(g, 0x50) = RGBAQ(col.r, col.g, col.b, col.a);
    PK64(g, 0x58) = 1;
    s = pk + 0x90;
    {
        unsigned int zt = self->flags & FXTRAIL_NO_ZTEST;
        /* flag holds this bit first so its constant start value below is not its first assignment. */
        flag = zt == 0;
        PK64(g, 0x60) = 0x0A0000F8 | ((unsigned long)flag << 32);
    }
    PK64(g, 0x68) = 0x4E;
    PK64(pk, 0x90) = (unsigned long)(unsigned int)((((unsigned int)sz1 >> 4) - 1) | 0x8000)
                   | (0x8152L << 45);
    PK32(s, 8) = 0xE;
    PK32(s, 0xC) = 0;
    {
        unsigned int mt = self->flags & FXTRAIL_USE_CAMERA;
        do { useMtx = mt != 0; } while (0);
    }
    {
    float mtx[4][4];
    cVec scl;
    cVec cam, side, up, fwd, p, rB0, rC0, rD0, rE0;
    cVec *pp, *pb, *pc, *pcam;
    int texW, texH;

    {
        float (*m)[4] = mtx;

        if (useMtx) {
            MtxCopy(m, D_005CAFF0);
        } else {
            unitMatrix(m);
            m[3][0] = (float)(0x800 - D_003C1180 / 2);
            m[3][1] = (float)(0x800 - D_003C118C / 2);
        }
    }
    CopyVec16From20_B62E0(&scl, self);
    VU0_LQC2_SQC2_MEM(4, &cam, &D_005CAFF0->eye);
    CVEC_ZERO(side);
    CVEC_ZERO(up);
    CVEC_ZERO(fwd);
    w = scl.y;
    step = (scl.x - w) / (float)self->segNum;
    if (self->flags2 & 2)
        do { step += step; } while (0);
    if (!useMtx) {
        up.x = 0.0f;
        up.z = 1.0f;
        up.y = 0.0f;
    }
    VU0_LQC2_SQC2_MEM(4, &p, self->pts);
    pp = &p;
    pb = &rB0;
    if (self->lift != 0.0f) {
        float len;
        cVec *pr, *pd;
        {
            cVec *a_ = pp;
            cVec *b_ = &D_005CAFF0->eye;
            cVec *r_ = &rC0;
            VU0_ZERO_VSUB_XYZ_MEM(&rC0, 0, a_, b_);
            VU0_LQC2(4, r_, 0);
            VU0_SQC2_MEM(4, &rB0, 0);
            pr = r_;
        }
        pd = &rD0;
        CVEC_ZERO(rE0);
        len = Tramp_001F7DF8_00101E28(pb);
        if (len > 0.0f) {
            float inv = 1.0f / len;
            rE0.x = rB0.x * inv;
            rE0.y = rB0.y * inv;
            rE0.z = rB0.z * inv;
            rE0.w = rB0.w;
        }
        VU0_LQC2(4, &rE0, 0);
        VU0_SQC2_MEM(4, &rD0, 0);
        VU0_LQC2(4, pd, 0);
        VU0_SQC2_MEM(4, &rE0, 0);
        VU0_VSCALE_XYZ_MEM(&rE0, 0, self->lift);
        VU0_LQC2(4, &rE0, 0);
        VU0_SQC2_MEM(4, &rC0, 0);
        VU0_VADD_XYZ_IP(&p, 0, pr);
    }
    sceVu0ApplyMatrix(pb, mtx, pp);
    {
        float z = rB0.w;
        if (z < 1.0f)
            z = 1.0f;
        depth = (int)z;
    }
    flag = 6;
    i = 0;
    depth += 50;
    if (self->segNum > 0) {
        int *iv, *ik;
        pc = &rC0;
        pcam = &cam;
        s = pk + 0x90;
        off = 0;
        do {
            unsigned int f2;
            int sx, sy, h;
            cVec *base = self->pts;
            cVec *cur = (cVec *)((char *)base + off);
            VU0_LQC2_SQC2_MEM(4, &p, cur);
            /* iv is set here and again below so it stays a register set at the loop top. */
            iv = (int *)&rC0;
            ik = iv;
            f2 = self->flags2;
            if (!(f2 & FXTRAIL_TWO_ROWS)) {
                if (i == 0) {
                    cVec *a_ = base + 1;
                    cVec *b_ = base;
                    VU0_ZERO_VSUB_XYZ_MEM(&rC0, 0, a_, b_);
                    VU0_LQC2(4, pc, 0);
                    VU0_SQC2_MEM(4, &rB0, 0);
                    fwd.x = rB0.x;
                    fwd.y = rB0.y;
                    fwd.z = rB0.z;
                    w = scl.y;
                } else {
                    cVec *a_ = cur;
                    cVec *b_ = cur - 1;
                    VU0_ZERO_VSUB_XYZ_MEM(&rC0, 0, a_, b_);
                    VU0_LQC2(4, pc, 0);
                    VU0_SQC2_MEM(4, &rB0, 0);
                    fwd.x = rB0.x;
                    fwd.y = rB0.y;
                    fwd.z = rB0.z;
                    if ((f2 & 2) && i >= self->segNum / 2) {
                        w -= step;
                        if (w < 0.0f)
                            w = 0.0f;
                    } else {
                        w += step;
                    }
                }
                iv = ik;
                if (useMtx) {
                    cVec *a_ = pp;
                    cVec *b_ = pcam;
                    VU0_ZERO_VSUB_XYZ_MEM(&rC0, 0, a_, b_);
                    VU0_LQC2(4, iv, 0);
                    VU0_SQC2_MEM(4, &rB0, 0);
                    up.x = rB0.x;
                    up.y = rB0.y;
                    up.z = rB0.z;
                }
                sceVu0OuterProduct(&side, &up, &fwd);
                sceVu0Normalize(&side, &side);
                sceVu0ScaleVector(&side, &side, w);
                p.x -= side.x;
                p.y -= side.y;
                p.z -= side.z;
            }
            sceVu0ApplyMatrix(pb, mtx, pp);
            sceVu0DivVector(pb, pb, rB0.w);
            sceVu0FTOI4Vector(iv, pb);
            if (((int *)&rC0)[2] < 0 || (sx = ((int *)&rC0)[0] >> 4, sy = ((int *)&rC0)[1] >> 4, h = D_003C1180 / 2, sx < 0x400 - h || D_003C1180 - h + 0xC00 < sx || sy < D_00586B80 - 0x400 || D_00586B80 + D_003C118C + 0x400 < sy))
                flag |= 1;
            PK64(s, 0x20) = (long)((int *)&rC0)[0] | ((long)((int *)&rC0)[1] << 16) | (((long)((int *)&rC0)[2] >> 4) << 32);
            if (flag & 7)
                PK64(s, 0x28) = 0xD;
            else
                PK64(s, 0x28) = 5;
            flag = (flag << 1) & 0xFF;
            if (self->flags2 & FXTRAIL_TWO_ROWS) {
                cVec *q2 = (cVec *)((char *)self->pts2 + off);
                if (pp != q2) {
                    p.x = q2->x;
                    p.y = q2->y;
                    p.z = q2->z;
                }
            } else {
                cVec *q2 = (cVec *)((char *)self->pts + off);
                if (pp != q2) {
                    p.x = q2->x;
                    p.y = q2->y;
                    p.z = q2->z;
                }
                p.x += side.x;
                p.y += side.y;
                p.z += side.z;
            }
            sceVu0ApplyMatrix(pb, mtx, pp);
            sceVu0DivVector(pb, pb, rB0.w);
            sceVu0FTOI4Vector(iv, pb);
            if (((int *)&rC0)[2] < 0 || (sx = ((int *)&rC0)[0] >> 4, sy = ((int *)&rC0)[1] >> 4, h = D_003C1180 / 2, sx < 0x400 - h || D_003C1180 - h + 0xC00 < sx || sy < D_00586B80 - 0x400 || D_00586B80 + D_003C118C + 0x400 < sy))
                flag |= 1;
            PK64(s, 0x40) = (long)((int *)&rC0)[0] | ((long)((int *)&rC0)[1] << 16) | (((long)((int *)&rC0)[2] >> 4) << 32);
            if (flag & 7)
                PK64(s, 0x48) = 0xD;
            else
                PK64(s, 0x48) = 5;
            do { i++; } while (0);
            s += 0x40;
            flag = (flag << 1) & 0xFE;
            off += 0x10;
        } while (i < self->segNum);
    }
    if (self->flags2 & FXTRAIL_TEXTURED) {
        float du, dv, u0, v0, vb;
        unsigned int fl;
        int k;
        char *t;
        func_002D5080(&D_004A4128[texId].buf[game()->frame & 1], &texW, &texH);
        du = (float)(texW / self->cols) / (float)texW;
        fl = self->flags;
        dv = (float)(texH / self->rows) / (float)texH;
        u0 = (float)(self->frame % self->cols) * du;
        vb = self->vOfs * dv;
        v0 = (float)(self->frame / self->cols) * dv;
        if (fl & FXTRAIL_FLIP_A) {
            u0 += du;
            du = -du;
        }
        if (fl & FXTRAIL_FLIP_B) {
            v0 += dv;
            dv = -dv;
        }
        for (k = 0, t = pk; k < self->segNum; k++, t += 0x40) {
            PKF(t, 0xA0) = u0;
            PKF(t, 0xA4) = vb + v0 + dv * (float)k / (float)(self->segNum - 1) * self->width;
            PK64(t, 0xA8) = 2;
            PKF(t, 0xC0) = u0 + du;
            PKF(t, 0xC4) = vb + v0 + dv * (float)k / (float)(self->segNum - 1) * self->width;
            PK64(t, 0xC8) = 2;
        }
    }
    {
        char *e = pk + (self->segNum << 6) + 0xA0;
        PK64(e, 0) = 0x0A0000F8;
        PK64(e, 8) = 0x4E;
        PK64(e, 0x10) = ((long)(D_003C1180 / 64) << 16) | 0x70;
        PK64(e, 0x18) = 0x4C;
        func_002FF748(self, depth, pk, 0);
    }
    }
}

__attribute__((section(".text.func_002EC398")))
void func_002EC398(cFxTrail *self)
{
    float fade;
    FxTrailLink *q;

    if (self->flags & FXTRAIL_HIDDEN)
        return;
    if (self->owner && (self->owner->flags & 2) && !((self->flags >> 7) & 1))
        return;
    if (self->life != 1) {
        func_002EDF70(self);
        return;
    }
    fade = 1.0f;
    if (self->fadeLen) {
        int a = self->fadeLen;
        fade = (float)(a - self->fadePos) / (float)a;
    }
    if (linkOn(self) == 1) {
        q = self->link;
        if ((q->flags >> 1) & 1)
            fade *= q->factor;
    }

    if (self->flags2 & FXTRAIL_WIDE)
        drawA(self, fade);
    else
        drawB(self, fade);
}
#else
INCLUDE_ASM("nonmatching", func_002EC398);
#endif
