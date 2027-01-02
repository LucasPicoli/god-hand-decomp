/* sn-2.95.3-136 matched TU. */
/* C++ for the vector operators, the return by value and mid-block declarations; C has none. */
/* 0x2E4280, slot 2 of the grid node's method table D_0044E300: builds the node's band. The start
 * and end points are two parts of the owner (7 and 8, or 13 and 14 when partSel is 1). The first
 * row of the ring profile, its second half moved out to the distance between them, is turned to
 * point from start to end and written to pts. With two rows or more, a second row runs from part 8
 * (or 14) to a point 0.05 to one side in the frame of part 10 (or 16). ring[36] and ring[37] then
 * take the two end points and ring[38] the offset point, and pts2 gets six vertices per quad: the
 * band's points moved by ring[36], [37] or [38] for shell 0, 1 or 2. Returns at once with no
 * owner. */
extern "C" {

#include "godhand/espGrid.h"
#include "godhand/espNodeFn.h"
#include "godhand/cOmBase.h"
#include "godhand/criStm.h"
#include "godhand/sceVu0.h"
#include "godhand/capVu0.h"
#include "godhand/fpu.h"
#include "godhand/vu0.h"

}
#include "godhand/cVecOps.h"

/* A part's world position. */
static inline cVecOp espGrid_partPos(cParts *c)
{
    return cVecOp(c->mtx[12], c->mtx[13], c->mtx[14]);
}

/* operator= (xyz, skipped when both are one vector: 0x2E432C). */
static inline void vecAssign(cVec &d, const cVec &s)
{
    cVec_copy3(&d, &s);
}

/* Copies n bits of vectors from s to d. Our guess: retail shifts the row's count by 7 and then
 * back by 3 (0x2E47D8, 0x2E47E8), so the size passes through a bit count. With rowStep << 4 at
 * both calls, 25 words differ (of 763). */
static inline void copyPts(cVec &d, const cVec &s, unsigned int n)
{
    func_003A5148(&d, &s, n >> 3);
}

extern "C" {

__attribute__((section(".text.func_002E4280")))
void func_002E4280(EspGridNode *self)
{
    unsigned int i, j;
    float h, len;

    func_002FBED0(self);
    if (self->anim.owner == 0)
        return;

    cVecOp from;
    cVecOp to;
    float m[4][4];
    cVecOp off;
    /* The part a position is read from: looked up into part, then copied to c, each time. Retail
     * copies $v0 to $v1 after every lookup (0x2E4304, 0x2E4374, 0x2E4434). With c alone, 759 for
     * 763 instructions. (cOmBase *), here and below: the owner is a model with parts here (partNum
     * at 0x2B4, children at 0x278: 0x2E42E0, 0x2E42F4). */
    cParts *part;
    cParts *c;

    switch (self->partSel) {
    case 0:
    default:
        part = cOmBase_childAtRange((cOmBase *)self->anim.owner, 7, 0);
        c = part;
        from = espGrid_partPos(c);
        part = cOmBase_childAtRange((cOmBase *)self->anim.owner, 8, 0);
        c = part;
        to = espGrid_partPos(c);
        break;
    case 1:
        part = cOmBase_childAtRange((cOmBase *)self->anim.owner, 13, 0);
        c = part;
        from = espGrid_partPos(c);
        part = cOmBase_childAtRange((cOmBase *)self->anim.owner, 14, 0);
        c = part;
        to = espGrid_partPos(c);
        break;
    }

    cVec d;
    {
        /* to - from, with the temporary's address in a pointer: retail forms it before to's
         * (0x2E4468, 0x2E446C) and reads the difference back through it (0x2E4484), though it
         * stores through $sp (0x2E4470, 0x2E4480). With operator-, 2 words differ (of 763). */
        cVec t;
        cVec *tp = &t;

        VU0_ZERO_VSUB_XYZ_MEM(&t, 0, &to, &from);
        VU0_LQC2_SQC2_MEM(4, &d, tp);
    }
    FPU_SQRT_S(h, d.x * d.x + d.z * d.z);
    FPU_SQRT_S(len, d.x * d.x + d.y * d.y + d.z * d.z);
    copyPts(self->pts[0], self->ring[0], self->rowStep << 7);
    for (i = self->rowStep >> 1; i < self->rowStep; i++)
        self->pts[i].z = len;
    VU0_VMOVE_XYZW(4, 0);
    VU0_VMR32_XYZW(5, 4);
    VU0_VMR32_XYZW(6, 5);
    VU0_VMR32_XYZW(7, 6);
    VU0_SQC2(4, m, 0x30);
    VU0_SQC2(5, m, 0x20);
    VU0_SQC2(6, m, 0x10);
    VU0_SQC2(7, m, 0x0);
    func_0030A700(m, m, -capVu0Atan2(d.y, h));
    sceVu0RotMatrixY(m, m, capVu0Atan2(d.x, d.z));
    sceVu0CopyVector(m[3], &from);
    for (i = 0; i < self->rowStep; i++)
        cVec_applyMatrix(&self->pts[i], m);

    if (self->rows1 >= 2) {
        switch (self->partSel) {
        case 0:
        default:
            part = cOmBase_childAtRange((cOmBase *)self->anim.owner, 8, 0);
            c = part;
            from = espGrid_partPos(c);
            off.x = -0.05f;
            off.y = 0.0f;
            off.z = 0.0f;
            cVec_applyMatrix(&off, cOmBase_childAtRange((cOmBase *)self->anim.owner, 10, 0)->mtx);
            to = off;
            break;
        case 1:
            part = cOmBase_childAtRange((cOmBase *)self->anim.owner, 14, 0);
            c = part;
            from = espGrid_partPos(c);
            off.x = 0.05f;
            off.y = 0.0f;
            off.z = 0.0f;
            cVec_applyMatrix(&off, cOmBase_childAtRange((cOmBase *)self->anim.owner, 16, 0)->mtx);
            to = off;
            break;
        }
        vecAssign(d, to - from);
        FPU_SQRT_S(h, d.x * d.x + d.z * d.z);
        FPU_SQRT_S(len, d.x * d.x + d.y * d.y + d.z * d.z);
        copyPts(self->pts[self->rowStep], self->ring[self->rowStep], self->rowStep << 7);
        for (i = self->rowStep >> 1; i < self->rowStep; i++)
            self->pts[i + self->rowStep].z = len;
        VU0_VMOVE_XYZW(4, 0);
        VU0_VMR32_XYZW(5, 4);
        VU0_VMR32_XYZW(6, 5);
        VU0_VMR32_XYZW(7, 6);
        VU0_SQC2(4, m, 0x30);
        VU0_SQC2(5, m, 0x20);
        VU0_SQC2(6, m, 0x10);
        VU0_SQC2(7, m, 0x0);
        func_0030A700(m, m, -capVu0Atan2(d.y, h));
        sceVu0RotMatrixY(m, m, capVu0Atan2(d.x, d.z));
        sceVu0CopyVector(m[3], &from);
        for (i = 0; i < self->rowStep; i++)
            cVec_applyMatrix(&self->pts[i + self->rowStep], m);
    }

    switch (self->partSel) {
    case 0:
    default:
        part = cOmBase_childAtRange((cOmBase *)self->anim.owner, 7, 0);
        c = part;
        vecAssign(self->ring[36], espGrid_partPos(c));
        part = cOmBase_childAtRange((cOmBase *)self->anim.owner, 8, 0);
        c = part;
        vecAssign(self->ring[37], espGrid_partPos(c));
        off.x = -0.05f;
        off.y = 0.0f;
        off.z = 0.0f;
        cVec_applyMatrix(&off, cOmBase_childAtRange((cOmBase *)self->anim.owner, 10, 0)->mtx);
        vecAssign(self->ring[38], off);
        break;
    case 1:
        part = cOmBase_childAtRange((cOmBase *)self->anim.owner, 13, 0);
        c = part;
        vecAssign(self->ring[36], espGrid_partPos(c));
        part = cOmBase_childAtRange((cOmBase *)self->anim.owner, 14, 0);
        c = part;
        vecAssign(self->ring[37], espGrid_partPos(c));
        off.x = 0.05f;
        off.y = 0.0f;
        off.z = 0.0f;
        cVec_applyMatrix(&off, cOmBase_childAtRange((cOmBase *)self->anim.owner, 16, 0)->mtx);
        vecAssign(self->ring[38], off);
        break;
    }

    EspBandOrder order = D_0044E2F0;

    for (j = 0; j < self->rows2; j++) {
        unsigned int row = j * 6;
        unsigned int shell = order.v[j] * 4;
        unsigned int dst = self->cols2 * row;
        unsigned int src = self->cols2 * shell;

        for (i = 0; i < self->cols2; i++) {
            vecAssign(self->pts2[dst + 0], self->band[src + 0] + self->ring[j + 36]);
            vecAssign(self->pts2[dst + 1], self->band[src + 1] + self->ring[j + 36]);
            vecAssign(self->pts2[dst + 2], self->band[src + 2] + self->ring[j + 36]);
            vecAssign(self->pts2[dst + 3], self->band[src + 1] + self->ring[j + 36]);
            vecAssign(self->pts2[dst + 4], self->band[src + 2] + self->ring[j + 36]);
            vecAssign(self->pts2[dst + 5], self->band[src + 3] + self->ring[j + 36]);
            src += 4;
            dst += 6;
        }
    }
}

}
