/* sn-2.95.3-136 matched TU. */
extern "C" {

/* SN C++ (the 001abe80.cc form): sibling blocks share stack slots as
 * retail's do, and the range test takes const int &. As plain C with a
 * by-value test: 130 words against retail's 137. */

#include "godhand/cOmBase.h"
#include "godhand/cOmBreak.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnit.h"

typedef struct cOm2d {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    cDamageTake *take;                  /* 0x600 */
} cOm2d;

/* A helper, not self->base.partNum in the loop test: the plain read is
 * 149 words against retail's 137. */
static __inline__ unsigned char getPartNum(cOmBase *b) { return b->partNum; }

static __inline__ cOmBase *childAtRange(cOmBase *b, int idx, int lo)
{
    if (cOmBase_inRange(idx, lo, b->partNum) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* cOm2d's setup: a take box with 1 hit point, layers 0 and 1 shown and 0x40
 * and 0x41 hidden, and groups 2 and 3 detached from their local and parent
 * matrices. Returns 1. */
__attribute__((section(".text.func_0019AF80")))
int func_0019AF80(cOm2d *self)
{
    cVec baseSize;

    func_001B6FB8(&self->base);

    cVec_set4(&baseSize, 1.2f, 2.0f, 1.2f, 1.0f);
    {
        cVec hitSize;
        cVec pos;

        cVec_set4(&hitSize, baseSize.x, baseSize.y, baseSize.z, 1.0f);
        cVec_set4(&pos, 0.0f, 0.0f, 0.0f, 1.0f);
        self->take = cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 2);
        if (self->take != 0) {
            cVec rot;

            cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
            func_001FD9D8((cDamageUnit *)self->take, (const struct cMatrix *)self->base.mtx, &pos, &rot, &hitSize);
        }
    }

    self->base.hpMax = 1;
    self->base.hp = 1;

    cOmBase_setMeshDispFromLayer(&self->base, 0, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 1, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 0x40, 0);
    cOmBase_setMeshDispFromLayer(&self->base, 0x41, 0);

    {
        int i;

        for (i = 2; i < 4; i++) {
            int j;

            for (j = D_004258D8[i].first;
                 j < D_004258D8[i].first + D_004258D8[i].num && j < getPartNum(&self->base);
                 j++) {
                childAtRange(&self->base, j, 0)->partFlags |= CPARTS_NO_LOCAL;
                childAtRange(&self->base, j, 0)->partFlags |= CPARTS_NO_PARENT;
            }
        }
    }

    return 1;
}

}
