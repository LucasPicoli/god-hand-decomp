/* sn-2.95.3-136 matched TU. */
extern "C" {

/* SN C++ (the 001abe80.cc form): sibling blocks share stack slots as
 * retail's do, and the range test takes const int &. As plain C with a
 * by-value test: 278 words against retail's 287. */

#include "godhand/cOmBase.h"
#include "godhand/cOmBreak.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cModel.h"

extern void cModel_calcParts(cModel *self);

/* A helper, not self->base.partNum in the loop test: the plain read is
 * 301 words against retail's 287. */
static __inline__ unsigned char getPartNum(cOmBase *b) { return b->partNum; }

static __inline__ cOmBase *childAtRange(cOmBase *b, int idx, int lo)
{
    if (cOmBase_inRange(idx, lo, b->partNum) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* cOl13's setup: a give box on the body (group 2), a take box on each
 * support (groups 0 and 1) with 1 hit point each, layers 0..2 shown and
 * 0x40..0x42 hidden, the parts rebuilt, and groups 3..5 detached from their
 * local and parent matrices. Returns 1. */
__attribute__((section(".text.func_00176D60")))
int func_00176D60(cOmBreakPart *self)
{
    int g;
    int i;

    func_001B6FB8(&self->base);
    {
        cVec giveSize;
        cVec giveOfs;

        cVec_set4(&giveSize, 7.5f, 0.4f, 2.0f, 1.0f);
        cVec_set4(&giveOfs, 0.0f, -0.2f, 0.0f, 1.0f);

        self->bodyHit = (cDamageUnit *)cDamageManage_CreateDamageGive(&D_00574380, 2, (struct cGameObj *)self);
        if (self->bodyHit != 0) {
            cOmBase *child = childAtRange(&self->base, D_004213A0[2].first, 0);
            cVec rot;

            cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
            func_001FD9D8(self->bodyHit,
                          (const struct cMatrix *)child->mtx,
                          &giveOfs, &rot, &giveSize);
            self->bodyHit->kind = 0x53;
            self->bodyHit->power = 10;
            cDamageUnit_SetDamageCollActive(self->bodyHit, 0);
        }

        {
            cVec takeSize;
            cVec takeOfs0;
            cVec takeOfs1;

            cVec_set4(&takeSize, 0.3f, 3.0f, 0.3f, 1.0f);
            cVec_set4(&takeOfs0, 0.0f, 0.0f, 0.0f, 1.0f);
            cVec_set4(&takeOfs1, 0.0f, 0.0f, 0.0f, 1.0f);

            self->partHit[0] = (cDamageUnit *)cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 2);
            self->partHit[1] = (cDamageUnit *)cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 2);

            if (self->partHit[0] != 0) {
                cOmBase *child = childAtRange(&self->base, D_004213A0[0].first, 0);
                cVec rot;

                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8(self->partHit[0],
                              (const struct cMatrix *)child->mtx,
                              &takeOfs0, &rot, &takeSize);
                self->partHit[0]->flags |= 1;
            }
            if (self->partHit[1] != 0) {
                cOmBase *child = childAtRange(&self->base, D_004213A0[1].first, 0);
                cVec rot;

                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8(self->partHit[1],
                              (const struct cMatrix *)child->mtx,
                              &takeOfs1, &rot, &takeSize);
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
    cModel_calcParts((cModel *)self);

    for (g = 3; g < 6; g++) {
        for (i = D_004213A0[g].first; i < D_004213A0[g].first + D_004213A0[g].num && i < getPartNum(&self->base); i++) {
            childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_LOCAL;
            childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_PARENT;
        }
    }

    return 1;
}

}
