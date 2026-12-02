/* sn-2.95.3-136 matched TU. */
extern "C" {

/* SN C++ (the 001abe80.cc form): sibling blocks share stack slots as
 * retail's do, and the range test takes const int &. As plain C with a
 * by-value test: 114 words against retail's 122. */

#include "godhand/cOmBase.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnit.h"

typedef struct cOm15 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x22];
    short timer;                        /* 0x602 */
    cDamageTake *bodyHit;               /* 0x604 */
} cOm15;

static __inline__ cOmBase *childAtRange(cOmBase *b, int idx, int lo)
{
    if (cOmBase_inRange(idx, lo, b->partNum) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* cOm15's setup: a take cylinder, layer 0 shown and 0x40 hidden, a 30-frame
 * timer, and parts 1..9 (as many as the model has) detached from their local
 * and parent matrices. Returns 1. */
__attribute__((section(".text.func_00192270")))
int func_00192270(cOm15 *self)
{
    cVec size;
    int i;

    func_001B6FB8(&self->base);
    cVec_set4(&size, 2.74f, 2.36f, 0.274f, 1.0f);
    {
        cVec cyl;
        cVec ofs;

        cVec_set4(&cyl, size.x, size.y, size.z, 1.0f);
        cVec_set4(&ofs, 0.0f, size.y * 0.5f, 0.0f, 1.0f);
        self->bodyHit = cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 2);
        if (self->bodyHit != 0) {
            cVec rot;

            cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
            cDamageUnit_AddDamageCollCylinder((cDamageUnit *)self->bodyHit,
                (const struct cMatrix *)self->base.mtx, &ofs, &rot, cyl.y, cyl.x * 0.5f);
        }
    }

    cOmBase_setMeshDispFromLayer(&self->base, 0, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 0x40, 0);
    self->timer = 30;

    for (i = 1; i < 10 && self->base.partNum != i; i++) {
        childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_LOCAL;
        childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_PARENT;
    }

    return 1;
}

}
