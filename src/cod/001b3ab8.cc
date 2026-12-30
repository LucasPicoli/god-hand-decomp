/* sn-2.95.3-136 matched TU. */
extern "C" {

/* SN C++ (the 001abe80.cc form): sibling blocks share stack slots as
 * retail's do, and the range test takes const int &. As plain C with a
 * by-value test: 356 words against retail's 363. */

#include "godhand/cOmBase.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cCollisionScroll.h"
#include "godhand/cOmb3.h"

extern const cCollBoxFaces D_00428718;

/* cOmb3's setup: a take cylinder with 75 hit points, two give cylinders, a
 * scroll-collision box on part 0, the point table cleared, the motion parameters at 0x60C..0x638,
 * layers 0 and 1 shown and 0x40 hidden, and parts 1..7 detached. Returns 1. */
__attribute__((section(".text.func_001B3AB8")))
int func_001B3AB8(cOmb3 *self)
{
    cVec size;
    int i;

    func_001B6FB8(&self->base);
    cVec_set4(&size, 0.8f, 2.2f, 0.8f, 1.0f);

    self->take = cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 2);
    if (self->take != 0) {
        cVec ofs;
        int frame[3];                  /* cOmBase_childAt's dead count store */
        cOmBase *child;
        cVec rot;

        cVec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);
        child = cOmBase_childAt(&self->base, frame, 0);
        cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
        cDamageUnit_AddDamageCollCylinder((cDamageUnit *)self->take,
                                          (const struct cMatrix *)child->mtx,
                                          &ofs, &rot, size.y, size.x * 0.7f);
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->take, 1);
    }

    self->base.hpMax = 75;
    self->base.hp = 75;

    self->hitA = cDamageManage_CreateDamageGive(&D_00574380, 1, (struct cGameObj *)self);
    if (self->hitA != 0) {
        cVec ofs;
        cOmBase *child;

        cVec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);
        {
            int frame[3];                  /* cOmBase_childAt's dead count store */
            child = cOmBase_childAt(&self->base, frame, 0);
        }
        {
            cVec rot;

            cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
            cDamageUnit_AddDamageCollCylinder((cDamageUnit *)self->hitA,
                                              (const struct cMatrix *)child->mtx,
                                              &ofs, &rot, size.y, size.x * 1.8f);
        }
        self->hitA->kind = 0x3E;
        self->hitA->power = 20;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->hitA, 0);
        {
            /* Through a local: self->hitA-> at both stores is 365 words against retail's 363. */
            cDamageGive *g = self->hitA;
            g->unk44 = 0xF0;
            g->unk40 = 0;
        }
    }

    self->hitB = cDamageManage_CreateDamageGive(&D_00574380, 0, (struct cGameObj *)self);
    if (self->hitB != 0) {
        cVec ofs;
        cOmBase *child;

        cVec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);
        {
            int frame[3];                  /* cOmBase_childAt's dead count store */
            child = cOmBase_childAt(&self->base, frame, 0);
        }
        {
            cVec rot;

            cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
            cDamageUnit_AddDamageCollCylinder((cDamageUnit *)self->hitB,
                                              (const struct cMatrix *)child->mtx,
                                              &ofs, &rot, size.y, size.x * 1.8f);
        }
        self->hitB->kind = 0x2F;
        self->hitB->power = 20;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->hitB, 0);
        {
            /* Through a local: self->hitB-> at both stores is 365 words against retail's 363. */
            cDamageGive *g = self->hitB;
            g->unk44 = 0xF0;
            g->unk40 = 0;
        }
    }

    {
        cVec ofs;
        cVec rot;
        cCollBoxFaces faces;
        int frame[3];                  /* cOmBase_childAt's dead count store */
        cOmBase *child;

        cVec_set4(&ofs, 0.0f, size.y * 0.5f, 0.0f, 1.0f);
        cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
        faces = D_00428718;
        child = cOmBase_childAt(&self->base, frame, 0);
        self->coll = func_0012EAD8(&D_005CAE50, self, child->mtx, &ofs, &rot, &size,
                                   &faces.face[0], &faces.face[1], &faces.face[2],
                                   &faces.face[3], &faces.face[4], &faces.face[5]);
    }

    self->base.flags2 |= 0x108;
    self->nodes = 0;
    self->nodeNum = 0;
    self->node = 0;
    self->speedMax = 0.06666667f;
    self->speed = 0;
    self->accel = 0.0044444446f;
    self->decel = 0.0044444446f;
    self->unk61C = 0.62831855f;
    self->unk620 = 0;
    self->unk624 = 0.0418879f;
    self->unk628 = 0.0418879f;
    self->unk62C = 90.0f;
    self->unk630 = 0;
    self->waitBase = 150.0f;
    self->wait = 0;
    self->base.mode = 0;
    self->base.phase = 0;
    self->base.step = 0;
    self->se = 0;
    self->pathFlags |= 4;

    cOmBase_setMeshDispFromLayer(&self->base, 0, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 1, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 0x40, 0);

    for (i = 1; i < 8 && self->base.partNum != i; i++) {
        cOmBase_childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_LOCAL;
        cOmBase_childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_PARENT;
    }

    return 1;
}

}
