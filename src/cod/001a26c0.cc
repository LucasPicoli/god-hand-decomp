/* sn-2.95.3-136 matched TU. */
extern "C" {

/* SN C++ (the 001abe80.cc form): sibling blocks share stack slots as
 * retail's do, and the range test takes const int &. As plain C with a
 * by-value test: 242 words against retail's 249. */

#include "godhand/cOmBase.h"
#include "godhand/cOmBreak.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnit.h"
#include "godhand/objField.h"
#include "godhand/vu0.h"

extern void CopyVec3ToField30_147C40(float *a0, float *a1);

/* A helper, not self->base.partNum in the loop test: the plain read is
 * 263 words against retail's 249. */
static __inline__ unsigned char getPartNum(cOmBase *b) { return b->partNum; }

static __inline__ cOmBase *childAtRange(cOmBase *b, int idx, int lo)
{
    if (cOmBase_inRange(idx, lo, b->partNum) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* cOm47's setup: two take boxes with 1 hit point each, layers 0..2 shown and
 * 0x40..0x42 hidden, groups 3..5 detached, and group 5's parts placed relative
 * to group 2. Returns 1. */
__attribute__((section(".text.func_001A26C0")))
int func_001A26C0(cOmPartBreak *self)
{
    func_001B6FB8(&self->base);

    {
        cVec hitSize;
        cVec pos0;
        cVec pos1;

        cVec_set4(&hitSize, 2.2f, 3.5f, 2.8f, 1.0f);
        cVec_set4(&pos0, -1.109f, 0.0f, 0.0f, 1.0f);
        cVec_set4(&pos1, 1.082f, 0.0f, 0.0f, 1.0f);

        self->partHit[0] = (cDamageUnit *)cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 2);
        self->partHit[1] = (cDamageUnit *)cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 2);
        if (self->partHit[0] != 0) {
            cVec rot;

            cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
            func_001FD9D8(self->partHit[0], (const struct cMatrix *)self->base.mtx, &pos0, &rot, &hitSize);
        }
        if (self->partHit[1] != 0) {
            cVec rot;

            cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
            func_001FD9D8(self->partHit[1], (const struct cMatrix *)self->base.mtx, &pos1, &rot, &hitSize);
        }
    }

    self->partHp[0] = 1;
    self->partHp[1] = 1;

    cOmBase_setMeshDispFromLayer(&self->base, 0, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 1, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 2, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 0x40, 0);
    cOmBase_setMeshDispFromLayer(&self->base, 0x41, 0);
    cOmBase_setMeshDispFromLayer(&self->base, 0x42, 0);

    {
        int i;

        for (i = 3; i < 6; i++) {
            int j;

            for (j = D_00427040[i].first;
                 j < D_00427040[i].first + D_00427040[i].num && j < getPartNum(&self->base);
                 j++) {
                childAtRange(&self->base, j, 0)->partFlags |= CPARTS_NO_LOCAL;
                childAtRange(&self->base, j, 0)->partFlags |= CPARTS_NO_PARENT;
            }
        }
    }

    {
        cVec base;
        unsigned int n;
        unsigned int k;

        /* The count read once: re-read in the loop test it is 25 words off. */
        n = D_00427040[5].num;
        VU0_SQC2_VF0_MEM(&base, 0);
        ForwardVec3At30_147C60(&base, childAtRange(&self->base, D_00427040[2].first, 0)->mtxLocal);

        for (k = 0; k < n; k++) {
            cOmBase *child = childAtRange(&self->base, D_00427040[5].first + k, 0);
            cVec pos;
            cVec ret;
            cVec diff;

            VU0_SQC2_VF0_MEM(&pos, 0);
            ForwardVec3At30_147C60(&pos, child->mtxLocal);
            /* pos -= base, copied back by name: retail has no self check, so not CVEC_SET_SUB. */
            VU0_ZERO_VSUB_XYZ_TO(&diff, 0, &pos, &base);
            VU0_LQC2(4, &diff, 0);
            VU0_SQC2_MEM(4, &ret, 0);
            pos.x = ret.x;
            pos.y = ret.y;
            pos.z = ret.z;
            CopyVec3ToField30_147C40(child->mtxLocal, &pos.x);
        }
    }

    return 1;
}

}
