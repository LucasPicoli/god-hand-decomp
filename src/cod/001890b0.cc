/* sn-2.95.3-136 matched TU. */
extern "C" {

/* SN C++ (the 001abe80.cc form): sibling blocks share stack slots as
 * retail's do, and the range test takes const int &. As plain C with a
 * by-value test: 322 words against retail's 329. */

#include "godhand/cOmBase.h"
#include "godhand/cOmBreak.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cModel.h"
#include "godhand/cVec.h"
#include "godhand/objField.h"
#include "godhand/vu0.h"

extern void CopyVec3ToField30_147C40(float *a0, float *a1);

/* A helper, not self->base.partNum in the loop test: the plain read is
 * 341 words against retail's 329. */
static __inline__ unsigned char getPartNum(cOmBase *b) { return b->partNum; }

static __inline__ cOmBase *childAtRange(cOmBase *b, int idx, int lo)
{
    if (cOmBase_inRange(idx, lo, b->partNum) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* cOm07's setup: a give box on the body (group 2), two take boxes with 1 hit
 * point each, layers 0..2 shown and 0x40..0x42 hidden, groups 3..5 detached,
 * and group 5's parts placed relative to group 2. Returns 1. */
__attribute__((section(".text.func_001890B0")))
int func_001890B0(cOmBreakTwo *self)
{
    int g, i;
    unsigned int n, k;

    func_001B6FB8(&self->base);
    {
        cVec size;
        cVec ofs;

        cVec_set4(&size, 2.5f, 0.5f, 7.5f, 1.0f);
        cVec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);
        self->bodyHit = cDamageManage_CreateDamageGive(&D_00574380, 2, (cGameObj *)self);
        if (self->bodyHit != 0) {
            cOmBase *child = childAtRange(&self->base, D_004236C0[2].first, 0);
            {
                cVec rot;

                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->bodyHit, (const struct cMatrix *)child->mtx, &ofs, &rot, &size);
                self->bodyHit->kind = 0x53;
                self->bodyHit->power = 10;
                cDamageUnit_SetDamageCollActive((cDamageUnit *)self->bodyHit, 0);
            }
        }
        {
            cVec size;
            cVec ofs0;
            cVec ofs1;

            cVec_set4(&size, 0.3f, 3.0f, 0.3f, 1.0f);
            cVec_set4(&ofs0, -1.8026f, 0.14f, -3.7497f, 1.0f);
            cVec_set4(&ofs1, -1.8126f, 0.14f, 3.3203f, 1.0f);
            self->partHit[0] = (cDamageUnit *)cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 2);
            self->partHit[1] = (cDamageUnit *)cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 2);
            if (self->partHit[0] != 0) {
                cVec rot;

                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8(self->partHit[0], (const struct cMatrix *)self->base.mtx, &ofs0, &rot, &size);
                self->partHit[0]->flags |= 1;
            }
            if (self->partHit[1] != 0) {
                cVec rot;

                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8(self->partHit[1], (const struct cMatrix *)self->base.mtx, &ofs1, &rot, &size);
                self->partHit[1]->flags |= 1;
            }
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
    for (g = 3; g < 6; g++) {
        for (i = D_004236C0[g].first; i < D_004236C0[g].first + D_004236C0[g].num && i < getPartNum(&self->base); i++) {
            childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_LOCAL;
            childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_PARENT;
        }
    }
    {
        cVec base;

        /* The count read once: re-read in the loop test it is 15 words off. */
        n = D_004236C0[5].num;
        VU0_SQC2_VF0_MEM(&base, 0);
        ForwardVec3At30_147C60(&base, childAtRange(&self->base, D_004236C0[2].first, 0)->mtxLocal);
        for (k = 0; k < n; k++) {
            cOmBase *child = childAtRange(&self->base, D_004236C0[5].first + k, 0);
            {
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
    }
    return 1;
}

}
