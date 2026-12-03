/* sn-2.95.3-136 matched TU. */
extern "C" {

/* SN C++ (the 001abe80.cc form): sibling blocks share stack slots as
 * retail's do, and the range test takes const int &. As plain C with a
 * by-value test: 276 words against retail's 283. */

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
 * 295 words against retail's 283. */
static __inline__ unsigned char getPartNum(cOmBase *b) { return b->partNum; }

static __inline__ cOmBase *childAtRange(cOmBase *b, int idx, int lo)
{
    if (cOmBase_inRange(idx, lo, b->partNum) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* cOm23's setup: a give box on the body (group 1), a take box with 1 hit
 * point, layers 0 and 1 shown and 0x40 and 0x41 hidden, groups 2 and 3
 * detached, and group 3's parts placed relative to group 1. Returns 1. */
__attribute__((section(".text.func_001977B0")))
int func_001977B0(cOmBreakOne *self)
{
    int g, i;
    unsigned int n, k;

    func_001B6FB8(&self->base);
    {
        cVec size;
        cVec ofs;

        cVec_set4(&size, 2.25f, 0.5f, 7.75f, 1.0f);
        cVec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);
        self->bodyHit = (cDamageUnit *)cDamageManage_CreateDamageGive(&D_00574380, 2, (cGameObj *)self);
        if (self->bodyHit != 0) {
            cOmBase *child = childAtRange(&self->base, D_00424FE0[1].first, 0);
            {
                cVec rot;

                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8(self->bodyHit, (const struct cMatrix *)child->mtx, &ofs, &rot, &size);
                self->bodyHit->kind = 0x53;
                self->bodyHit->power = 10;
                cDamageUnit_SetDamageCollActive(self->bodyHit, 0);
            }
        }
        {
            cVec size;
            cVec ofs;

            cVec_set4(&size, 0.4f, 3.75f, 0.4f, 1.0f);
            cVec_set4(&ofs, -2.0f, 0.0f, 3.45f, 1.0f);
            self->partHit = (cDamageUnit *)cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 2);
            if (self->partHit != 0) {
                cVec rot;

                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8(self->partHit, (const struct cMatrix *)self->base.mtx, &ofs, &rot, &size);
                self->partHit->flags |= 1;
            }
        }
    }
    self->partHp = 1;
    cOmBase_setMeshDispFromLayer(&self->base, 0, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 1, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 0x40, 0);
    cOmBase_setMeshDispFromLayer(&self->base, 0x41, 0);
    for (g = 2; g < 4; g++) {
        for (i = D_00424FE0[g].first; i < D_00424FE0[g].first + D_00424FE0[g].num && i < getPartNum(&self->base); i++) {
            childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_LOCAL;
            childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_PARENT;
        }
    }
    {
        cVec base;

        /* The count read once: re-read in the loop test it is 64 words off. */
        n = D_00424FE0[3].num;
        VU0_SQC2_VF0_MEM(&base, 0);
        ForwardVec3At30_147C60(&base, childAtRange(&self->base, D_00424FE0[1].first, 0)->mtxLocal);
        for (k = 0; k < n; k++) {
            cOmBase *child = childAtRange(&self->base, D_00424FE0[3].first + k, 0);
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
