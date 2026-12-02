/* sn-2.95.3-136 matched TU. */
extern "C" {

/* SN C++ (the 001abe80.cc form): sibling blocks share stack slots as
 * retail's do, and the range test takes const int &. As plain C with a
 * by-value test: 249 words against retail's 255. */

#include "godhand/cOmBase.h"
#include "godhand/cOm1f.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cObjBase.h"
#include "godhand/espSys.h"

extern void espSys_effDataRegist(void *self, int id, void *data);

static __inline__ cOmBase *childAtRange(cOmBase *b, int idx, int lo)
{
    if (cOmBase_inRange(idx, lo, b->partNum) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* cOm1f's setup: a give box and a take box on part 2, 120 hit points, a solid
 * sphere on part 2, layer 0x42 hidden, parts 3..8 detached, set type 0,
 * effect data 0x177 registered and an effect started, state bytes cleared.
 * Returns 1. */
__attribute__((section(".text.func_00194080")))
int func_00194080(cOm1f *self)
{
    cVec baseSize;

    func_001B6FB8(&self->base);
    cVec_set4(&baseSize, 2.2f, 2.5f, 2.2f, 1.0f);

    {
        cVec giveSize;
        cVec ofs;

        cVec_set4(&giveSize, baseSize.x - 0.1f, baseSize.y, baseSize.z - 0.1f, 1.0f);
        cVec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);

        self->give = cDamageManage_CreateDamageGive(&D_00574380, 2, (struct cGameObj *)self);
        if (self->give != 0) {
            int frame[3];                  /* cOmBase_childAt's dead count store */
            cOmBase *child = cOmBase_childAt(&self->base, frame, 2);
            cVec rot;

            cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
            self->giveId = func_001FD9D8((cDamageUnit *)self->give,
                                         (const struct cMatrix *)child->mtx,
                                         &ofs, &rot, &giveSize);
            self->give->kind = 0x54;
            self->give->power = 9999;
            self->give->flags |= 1;
            cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give, 0);
        }

        {
            cVec takeSize;

            cVec_set4(&takeSize, baseSize.x, baseSize.y, baseSize.z, 1.0f);
            self->take = cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 2);
            if (self->take != 0) {
                int frame[3];                  /* cOmBase_childAt's dead count store */
                cOmBase *child = cOmBase_childAt(&self->base, frame, 2);
                cVec rot;

                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                self->takeId = func_001FD9D8((cDamageUnit *)self->take,
                                             (const struct cMatrix *)child->mtx,
                                             &ofs, &rot, &takeSize);
                cDamageUnit_SetDamageCollActive((cDamageUnit *)self->take, 1);
            }
        }
    }

    self->base.hpMax = 120;
    self->base.hp = 120;
    {
        /* The manager through a local: &D_00462FC0 at each call is 253 words against retail's 255. */
        cCollisionSolidManage *solid = &D_00462FC0;
        float rad = baseSize.x * 0.5f + 0.3f;
        cOmBase *child;

        cCollisionSolidManage_CreateUnit(solid, (struct cGameObj *)self, 0, 0.3f);
        {
            int frame[3];                  /* cOmBase_childAt's dead count store */

            child = cOmBase_childAt(&self->base, frame, 2);
        }
        {
            cVec sphereOfs;

            cVec_set4(&sphereOfs, 0.0f, 1.0f, 0.0f, 1.0f);
            cCollisionSolidManage_CreateSphere(solid, (struct cGameObj *)self,
                                               (const struct cMatrix *)child->mtx,
                                               &sphereOfs, rad);
        }
    }

    cOmBase_setMeshDispFromLayer(&self->base, 0x42, 0);
    {
        int i;

        for (i = 3; i < 9 && self->base.partNum != i; i++) {
            childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_LOCAL;
            childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_PARENT;
        }
    }

    self->base.objFlags |= CMODEL_F_HIDDEN;
    self->base.flags2 = (self->base.flags2 & ~COMBASE_FLAG_HIDDEN) | 0x1188;
    cOm1f_changeSetType(self, 0);
    {
        char *pack = (char *)self->base.pack;

        espSys_effDataRegist(D_007419A0, 0x177, (void *)(*(int *)(pack + 0xC) + (int)pack));
    }
    SetEffect(1, 1, (cObj *)self, 0, 1, EFFECT_FOLLOW_OWNER);
    self->base.mode = 0;
    self->base.phase = 0;
    self->base.step = 0;
    self->base.stepArg = 0;
    return 1;
}

}
