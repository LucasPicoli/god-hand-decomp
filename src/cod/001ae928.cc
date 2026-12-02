/* sn-2.95.3-136 matched TU. */
extern "C" {

/* SN C++ (the 001abe80.cc form): sibling blocks share stack slots as
 * retail's do, and the range test takes const int &. As plain C with a
 * by-value test: 277 words against retail's 289. */

#include "godhand/cOmBase.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cScrSpriteDraw.h"

typedef struct cOm5d {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    cDamageTake *take;                  /* 0x600 */
    char unk604[0x8];
    float child1AnchorY;                /* 0x60C */
    char unk610[0x980 - 0x610];
    int unk980;                         /* 0x980 */
    char unk984[0xAF0 - 0x984];
    unsigned char unkAF0;               /* 0xAF0 */
    char unkAF1[3];
    int unkAF4;                         /* 0xAF4 */
} cOm5d;

/* Read here as bytes ([1] picks the hit-point factor); other files declare
 * it as unsigned short. */
extern unsigned char D_00747A50[];
extern cVec D_00747B00;

static __inline__ cOmBase *childAtRange(cOmBase *b, int idx, int lo)
{
    if (cOmBase_inRange(idx, lo, b->partNum) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* cOm5d's setup: a take cylinder on part 0, 140 hit points times the stage's
 * factor (D_00747A50[1]), a solid sphere on part 0, layers 0..3 shown and 0x40
 * hidden, parts 2..8 detached, and the anchors of parts 1 and 0 lowered by
 * 0.4 and 2.4 (part 1's old height kept at 0x60C). Returns 1. */
__attribute__((section(".text.func_001AE928")))
int func_001AE928(cOm5d *self)
{
    /* A local: retail subtracts it from 2.2 at run time (sub.s at 0x1AE9BC);
     * the folded constants are 284 words against retail's 289. */
    float radius;
    float scale;
    int n;
    int i;

    func_001B6FB8(&self->base);
    radius = 0.5f;
    {
        cVec ofs;

        cVec_set4(&ofs, 0.0f, -1.0f, 0.0f, 1.0f);
        self->take = cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 1);
        if (self->take != 0) {
            int frame[3];                  /* cOmBase_childAt's dead count store */
            cOmBase *child = cOmBase_childAt(&self->base, frame, 0);

            cDamageUnit_AddDamageCollCylinder((cDamageUnit *)self->take,
                                              (const struct cMatrix *)child->mtx,
                                              &ofs, &D_00747B00, 2.2f - radius, 0.5f);
            self->take->flags |= 1;
            cDamageUnit_SetDamageCollActive((cDamageUnit *)self->take, 0);
        }

        switch (D_00747A50[1]) {
        default:
        case 1: scale = 1.0f; break;
        case 2: scale = 1.3f; break;
        case 3: scale = 1.6f; break;
        case 4: scale = 2.0f; break;
        case 5: scale = 2.3f; break;
        case 6: scale = 2.6f; break;
        case 7: scale = 3.0f; break;
        case 8: scale = 3.3f; break;
        }
        n = func_0031ED08(scale * 140.0f);
        self->base.hpMax = n;
        if (n < self->base.hpMax) {
            self->base.hp = n;
        } else {
            self->base.hp = self->base.hpMax;
        }

        {
            /* The manager through a local: &D_00462FC0 at each call is 95 words off. */
            cCollisionSolidManage *solid = &D_00462FC0;
            int frame[3];                  /* cOmBase_childAt's dead count store */
            cOmBase *child;
            cVec sphereOfs;

            cCollisionSolidManage_CreateUnit(solid, (struct cGameObj *)self, 1, 0.3f);
            child = cOmBase_childAt(&self->base, frame, 0);
            cVec_set4(&sphereOfs, 0.0f, radius + ofs.y, 0.0f, 1.0f);
            cCollisionSolidManage_CreateSphere(solid, (struct cGameObj *)self,
                                               (const struct cMatrix *)child->mtx,
                                               &sphereOfs, 0.5f);
        }
    }

    cOmBase_setMeshDispFromLayer(&self->base, 0, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 1, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 2, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 3, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 0x40, 0);

    for (i = 2; i < 9 && self->base.partNum != i; i++) {
        childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_LOCAL;
        childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_PARENT;
    }

    self->base.flags2 |= 0x3188;
    /* Retail switches the take volume off a second time here (0x1AEC7C; the first is at 0x1AE9E8). */
    if (self->take != 0) {
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->take, 0);
    }

    self->unk980 = 0;
    self->unkAF0 = 0;
    if (childAtRange(&self->base, 1, 0) != 0) {
        self->child1AnchorY = childAtRange(&self->base, 1, 0)->anchor->y;
        childAtRange(&self->base, 1, 0)->anchor->y -= 0.4f;
    }
    {
        int frame[3];                  /* cOmBase_childAt's dead count store */

        if (cOmBase_childAt(&self->base, frame, 0) != 0) {
            cOmBase_childAt(&self->base, frame, 0)->anchor->y -= 2.4f;
        }
    }

    self->unkAF4 = 0;
    self->base.objFlags |= CMODEL_F_SHOWN;
    return 1;
}

}
