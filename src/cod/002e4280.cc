/* sn-2.95.3-136 matched TU. */
/* C++ for cVec's operators. As C, with helpers for them, 745 for 763 instructions. */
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

/* Part n of the owner, or 0. Our guess: cOmBase_childAtRange with its two returns as one. Retail
 * has the result in $v0 and copies it to $v1 (0x2E42FC to 0x2E4304); with that helper, 755 for 763
 * instructions. */
static inline cParts *espGrid_part(const EspGridNode *self, int n)
{
    /* (cOmBase *): the owner is a model with parts here (partNum, children: 0x2E42E0, 0x2E42F4) */
    cOmBase *b = (cOmBase *)self->anim.owner;

    return (cOmBase_inRange(n, 0, b->partNum) & 0xFF) ? b->children[n] : 0;
}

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
    cParts *c;

    switch (self->partSel) {
    case 0:
    default:
        c = espGrid_part(self, 7);
        from = espGrid_partPos(c);
        c = espGrid_part(self, 8);
        to = espGrid_partPos(c);
        break;
    case 1:
        c = espGrid_part(self, 13);
        from = espGrid_partPos(c);
        c = espGrid_part(self, 14);
        to = espGrid_partPos(c);
        break;
    }

    cVec d;
    {
        /* to - from. The pointer to the temporary is our guess: retail forms its address before
         * to's (0x2E4468, 0x2E446C) and reads the difference back through it (0x2E4484), though
         * it stores through $sp (0x2E4470, 0x2E4480). Without the pointer, 9 words differ (of
         * 763). */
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
            c = espGrid_part(self, 8);
            from = espGrid_partPos(c);
            off.x = -0.05f;
            off.y = 0.0f;
            off.z = 0.0f;
            cVec_applyMatrix(&off, espGrid_part(self, 10)->mtx);
            to = off;
            break;
        case 1:
            c = espGrid_part(self, 14);
            from = espGrid_partPos(c);
            off.x = 0.05f;
            off.y = 0.0f;
            off.z = 0.0f;
            cVec_applyMatrix(&off, espGrid_part(self, 16)->mtx);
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
        c = espGrid_part(self, 7);
        vecAssign(self->ring[36], espGrid_partPos(c));
        c = espGrid_part(self, 8);
        vecAssign(self->ring[37], espGrid_partPos(c));
        off.x = -0.05f;
        off.y = 0.0f;
        off.z = 0.0f;
        cVec_applyMatrix(&off, espGrid_part(self, 10)->mtx);
        vecAssign(self->ring[38], off);
        break;
    case 1:
        c = espGrid_part(self, 13);
        vecAssign(self->ring[36], espGrid_partPos(c));
        c = espGrid_part(self, 14);
        vecAssign(self->ring[37], espGrid_partPos(c));
        off.x = 0.05f;
        off.y = 0.0f;
        off.z = 0.0f;
        cVec_applyMatrix(&off, espGrid_part(self, 16)->mtx);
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
