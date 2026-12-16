/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cDamageManage.h"
#include "godhand/cObj.h"
#include "godhand/cOmWeapon.h"

/* cEm00's Release (retail Release__4cObj is cObj's; this is entry 9, 0x48, of
 * the method table D_004479C8): ReleaseObj calls it on an enemy, and the
 * destructor func_00202058 calls it too. Releases what the enemy owns, in this
 * order: the cloth's pendulum records (func_002714B0); the take, whose pointer
 * and sphere ids (-1) are cleared only when ClearAndResetFields_1FE278 returns
 * nonzero; each of the five gives the same way, through
 * cDamageManage_ReleaseDamageGive; the weapons and objects at 0x6EC..0x70C and
 * 0x730..0x738 (cOmBase_dieCommon), not held or heldWeapon; the companion
 * objects at 0x1964..0x1974 and the child objects at 0x73C..0x758
 * (ReleaseObj); then its collision unit. The (cOmBase *) and (struct cObj *)
 * casts are on fields cEm00.h types as int, as main's other readers of them
 * do; the weapons pass their base. */
__attribute__((section(".text.cEm00_Release")))
void cEm00_Release(cEm00 *self)
{
    int i;

    NoOp_208260(self);
    func_002714B0(self);
    if (ClearAndResetFields_1FE278(&D_00574380, self->take) != 0) {
        self->take = 0;
        for (i = 4; i >= 0; i--) {
            self->sphereId[i] = -1;
        }
    }
    if (cDamageManage_ReleaseDamageGive(&D_00574380, self->give[0].give) != 0) {
        self->give[0].give = 0;
        self->give[0].colIdx = -1;
    }
    if (cDamageManage_ReleaseDamageGive(&D_00574380, self->give[1].give) != 0) {
        self->give[1].give = 0;
        self->give[1].colIdx = -1;
    }
    if (cDamageManage_ReleaseDamageGive(&D_00574380, self->give[2].give) != 0) {
        self->give[2].give = 0;
        self->give[2].colIdx = -1;
    }
    if (cDamageManage_ReleaseDamageGive(&D_00574380, self->give[3].give) != 0) {
        self->give[3].give = 0;
        self->give[3].colIdx = -1;
    }
    if (cDamageManage_ReleaseDamageGive(&D_00574380, self->give[4].give) != 0) {
        self->give[4].give = 0;
        self->give[4].colIdx = -1;
    }
    if (self->unk6EC != 0) {
        cOmBase_dieCommon(&self->unk6EC->base);
        self->unk6EC = 0;
    }
    if (self->weapon366 != 0) {
        cOmBase_dieCommon(&self->weapon366->base);
        self->weapon366 = 0;
    }
    if (self->fx2 != 0) {
        cOmBase_dieCommon((cOmBase *)self->fx2);    /* an int field in cEm00.h */
        self->fx2 = 0;
    }
    if (self->fx3 != 0) {
        cOmBase_dieCommon((cOmBase *)self->fx3);    /* an int field in cEm00.h */
        self->fx3 = 0;
    }
    if (self->fx4 != 0) {
        cOmBase_dieCommon((cOmBase *)self->fx4);    /* an int field in cEm00.h */
        self->fx4 = 0;
    }
    if (self->weapon375 != 0) {
        cOmBase_dieCommon(&self->weapon375->base);
        self->weapon375 = 0;
    }
    if (self->fx6 != 0) {
        cOmBase_dieCommon((cOmBase *)self->fx6);    /* an int field in cEm00.h */
        self->fx6 = 0;
    }
    if (self->weapon369 != 0) {
        cOmBase_dieCommon(&self->weapon369->base);
        self->weapon369 = 0;
    }
    if (self->weapon36D != 0) {
        cOmBase_dieCommon(&self->weapon36D->base);
        self->weapon36D = 0;
    }
    if (self->unk70C != 0) {
        cOmBase_dieCommon((cOmBase *)self->unk70C);    /* an int field in cEm00.h */
        self->unk70C = 0;
    }
    if (self->unk730 != 0) {
        cOmBase_dieCommon((cOmBase *)self->unk730);    /* an int field in cEm00.h */
        self->unk730 = 0;
    }
    if (self->gotoEffect != 0) {
        cOmBase_dieCommon(self->gotoEffect);
        self->gotoEffect = 0;
    }
    if (self->obj212 != 0) {
        ReleaseObj(self->obj212);
        self->obj212 = 0;
    }
    if (self->obj27A != 0) {
        ReleaseObj(self->obj27A);
        self->obj27A = 0;
    }
    if (self->obj253 != 0) {
        ReleaseObj(self->obj253);
        self->obj253 = 0;
    }
    /* As retail: releasing obj257 or obj27F clears obj253, not the field
     * released, so those two keep their pointers. obj253 is 0 since the block
     * above, so the second obj253 block never runs. */
    if (self->obj257 != 0) {
        ReleaseObj(self->obj257);
        self->obj253 = 0;
    }
    if (self->obj27F != 0) {
        ReleaseObj(self->obj27F);
        self->obj253 = 0;
    }
    if (self->obj253 != 0) {
        ReleaseObj(self->obj253);
        self->obj253 = 0;
    }
    if (self->unk73C != 0) {
        ReleaseObj(self->unk73C);
        self->unk73C = 0;
    }
    if (self->subA != 0) {
        ReleaseObj((struct cObj *)self->subA);    /* an int field in cEm00.h */
        self->subA = 0;
    }
    if (self->unk744 != 0) {
        ReleaseObj(self->unk744);
        self->unk744 = 0;
    }
    if (self->sub0 != 0) {
        ReleaseObj((struct cObj *)self->sub0);    /* an int field in cEm00.h */
        self->sub0 = 0;
    }
    if (self->sub1 != 0) {
        ReleaseObj((struct cObj *)self->sub1);    /* an int field in cEm00.h */
        self->sub1 = 0;
    }
    if (self->sub2 != 0) {
        ReleaseObj((struct cObj *)self->sub2);    /* an int field in cEm00.h */
        self->sub2 = 0;
    }
    for (i = 0; i < 2; i++) {
        if (self->unk754[i] != 0) {
            ReleaseObj(self->unk754[i]);
            self->unk754[i] = 0;
        }
    }
    /* (struct cGameObj *): an upcast; cEm00 starts with cGameObj's fields. */
    cCollisionSolidManage_ReleaseUnit(&D_00462FC0, (struct cGameObj *)self);
}
