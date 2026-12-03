/* sn-2.95.3-136 matched TU. */
extern "C" {

/* SN C++ (the 001abe80.cc form): sibling blocks share stack slots as
 * retail's do, and the range test takes const int &. As plain C with a
 * by-value test: 395 words against retail's 393. */

#include "godhand/cOmBase.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cGrid.h"
#include "godhand/cObjBase.h"

typedef struct cOm59 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x604 - 0x5E0];
    cDamageTake *take;                  /* 0x604 */
    cDamageGive *give;                  /* 0x608 */
    cCollisionScrollSolid *coll0;       /* 0x60C */
    cCollisionScrollSolid *coll1;       /* 0x610 */
    cCollisionScrollSolid *coll2;       /* 0x614 */
    int takeId;                         /* 0x618 */
    int giveSphereId;                   /* 0x61C */
    int giveBoxId;                      /* 0x620 */
    char unk624[0x9A0 - 0x624];
    int unk9A0;                         /* 0x9A0 */
    int unk9A4;                         /* 0x9A4 */
    char unk9A8[0x9EC - 0x9A8];
    int effKind0;                       /* 0x9EC first idle effect, 0x4E2 for none */
    int effId0;                         /* 0x9F0 0x101 for none */
    int effKind1;                       /* 0x9F4 second idle effect */
    int effId1;                         /* 0x9F8 */
} cOm59;

extern char D_005CAE50[];
extern const cCollBoxFaces D_00427BF0;

/* cOm59's setup: a take box on part 4, a give sphere and box (parts 10 and 4),
 * a solid sphere on part 10, three scroll-collision boxes switched off, 200 hit
 * points, each of its two idle effects unless that effect's kind is 0x4E2 or
 * its id 0x101, and phase 4. Returns 1. */
__attribute__((section(".text.func_001A9A30")))
int func_001A9A30(cOm59 *self)
{
    cVec baseSize;
    cVec boxSize;
    cVec boxOfs;
    cVec zeroRot;

    func_001B6FB8(&self->base);
    cVec_set4(&baseSize, 4.0f, 5.0f, 5.0f, 1.0f);
    cVec_set4(&boxSize, baseSize.x, baseSize.y, baseSize.z, 1.0f);
    cVec_set4(&boxOfs, 0.0f, -2.5f, boxSize.z * 0.5f, 1.0f);

    self->base.drawPrio = 0;
    self->unk9A0 = 0;
    self->unk9A4 = 0;
    self->base.drawKind = 1;
    self->base.id = 0xD;
    cVec_set4(&zeroRot, 0.0f, 0.0f, 0.0f, 1.0f);

    self->take = cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 1);
    if (self->take != 0) {
        int frame[3];                  /* cOmBase_childAt's dead count store */
        cOmBase *child = cOmBase_childAt(&self->base, frame, 4);
        cVec rot;

        cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
        self->takeId = func_001FD9D8((cDamageUnit *)self->take,
                                     (const struct cMatrix *)child->mtx,
                                     &boxOfs, &rot, &boxSize);
        self->take->flags |= 1;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->take, 0);
    }

    self->give = cDamageManage_CreateDamageGive(&D_00574380, 2, (struct cGameObj *)self);
    if (self->give != 0) {
        cOmBase *child;

        {
            int frame[3];                  /* cOmBase_childAt's dead count store */
            child = cOmBase_childAt(&self->base, frame, 10);
        }
        {
            cVec spOfs;

            cVec_set4(&spOfs, 0.0f, 0.0f, 1.5f, 1.0f);
            self->giveSphereId = cDamageUnit_AddDamageCollSphere(
                (cDamageUnit *)self->give, (const struct cMatrix *)child->mtx,
                &spOfs, 2.0f);
        }
        {
            int frame[3];                  /* cOmBase_childAt's dead count store */
            child = cOmBase_childAt(&self->base, frame, 4);
        }
        {
            cVec rot;

            cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
            self->giveBoxId = func_001FD9D8((cDamageUnit *)self->give,
                                            (const struct cMatrix *)child->mtx,
                                            &boxOfs, &rot, &boxSize);
        }
        self->give->kind = 0x52;
        self->give->power = 20;
        self->give->flags |= 1;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give, 0);
    }

    {
        /* The manager through a local: &D_00462FC0 at each call is 392 words
         * against retail's 393. */
        cCollisionSolidManage *solid = &D_00462FC0;
        cOmBase *child;

        cCollisionSolidManage_CreateUnit(solid, (struct cGameObj *)self, 0, 1.0f);
        {
            int frame[3];                  /* cOmBase_childAt's dead count store */
            child = cOmBase_childAt(&self->base, frame, 10);
        }
        {
            cVec spOfs;

            cVec_set4(&spOfs, 0.0f, 0.5f, 0.0f, 1.0f);
            cCollisionSolidManage_CreateSphere(solid, (struct cGameObj *)self,
                                               (const struct cMatrix *)child->mtx,
                                               &spOfs, 2.0f);
        }
    }
    cCollisionSolidManage_SetActive(&D_00462FC0, (struct cGameObj *)self, 1);

    {
        cVec c0;
        cVec c1;
        cVec c2;
        cVec csize;
        cCollBoxFaces faces;
        float *mtx;                     /* self->base.mtx at each call: 4 words off */

        cVec_set4(&c0, 0.0f, 0.0f, 10.0f, 1.0f);
        cVec_set4(&c1, 0.0f, 0.0f, 15.0f, 1.0f);
        cVec_set4(&c2, 0.0f, 0.0f, 20.0f, 1.0f);
        cVec_set4(&csize, 3.0f, 5.5f, 3.0f, 1.0f);
        faces = D_00427BF0;
        mtx = self->base.mtx;

        self->coll0 = func_0012EAD8(D_005CAE50, self, mtx, &c0, &zeroRot, &csize,
                                    &faces.face[0], &faces.face[1], &faces.face[2],
                                    &faces.face[3], &faces.face[4], &faces.face[5]);
        self->coll1 = func_0012EAD8(D_005CAE50, self, mtx, &c1, &zeroRot, &csize,
                                    &faces.face[0], &faces.face[1], &faces.face[2],
                                    &faces.face[3], &faces.face[4], &faces.face[5]);
        self->coll2 = func_0012EAD8(D_005CAE50, self, mtx, &c2, &zeroRot, &csize,
                                    &faces.face[0], &faces.face[1], &faces.face[2],
                                    &faces.face[3], &faces.face[4], &faces.face[5]);
    }

    /* Signed masks: flags &= ~1 is 394 words against retail's 393. */
    self->coll0->flags = (int)self->coll0->flags & ~1;
    self->coll1->flags = (int)self->coll1->flags & ~1;
    self->coll2->flags = (int)self->coll2->flags & ~1;
    self->base.hpMax = 200;
    self->base.hp = 200;
    self->base.objFlags |= CMODEL_F_HIDDEN;
    self->base.flags2 &= ~COMBASE_FLAG_HIDDEN;
    self->base.flags2 |= 0x1588;

    if (self->effKind0 != 0x4E2 && self->effId0 != 0x101) {
        SetEffect(self->effKind0, self->effId0, (cObj *)self, 0, 3, EFFECT_FOLLOW_OWNER);
    }
    if (self->effKind1 != 0x4E2 && self->effId1 != 0x101) {
        SetEffect(self->effKind1, self->effId1, (cObj *)self, 0, 0xB, (cObj *)self);
    }

    self->base.mode = 0;
    self->base.phase = 4;
    self->base.step = 0;
    self->base.stepArg = 0;
    return 1;
}

}
