/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cDamageGive.h"
#include "godhand/vu0.h"

/* Arms give 4, the enemy's attack volume, for attack kind: sets the give's
 * kind and power, turns its nodes on, and moves and scales its volume.
 *   kind 0 (and any kind above 4): kind 0x2E, power 10, offset 0, scale 2
 *   kind 1: kind 0x2F, power 20, offset 0, scale 2
 *   kind 2: kind 0x2E, power 1, offset (0, -2, 0), scale (0.3, 1, 0.3)
 *   kind 3: kind 0x2F, power 20, offset 0, scale 2.5
 *   kind 4: kind 0x2E, power 1, offset (0, -0.5, 0), scale (1, 1.5, 1)
 * Then the give's hit vector is pos - posA (x, y, z), unk40 goes to -1 and
 * unk44 to 0. */
__attribute__((section(".text.cEm00_armAttackGive")))
void cEm00_armAttackGive(cEm00 *self, unsigned int kind)
{
    cVec ofs;
    cVec scale;
    cVec hit;
    cVec dir;
    cVec delta;
    cDamageGive *give;

    VU0_SQC2_VF0_MEM(&ofs, 0);
    VU0_SQC2_VF0_MEM(&scale, 0);
    ofs.x = 0.0f;
    ofs.y = 0.0f;
    ofs.z = 0.0f;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    /* The (cDamageUnit *) casts: a give starts with cDamageUnit's fields
     * (CDAMAGE_UNIT_FIELDS), and the unit functions take a cDamageUnit. */
    switch (kind) {
    case 0:
    default:
        self->give[4].give->kind = 0x2E;
        self->give[4].give->power = 0xA;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[4].give, 1);
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 0.0f;
        scale.x = 2.0f;
        scale.y = 2.0f;
        scale.z = 2.0f;
        break;
    case 1:
        self->give[4].give->kind = 0x2F;
        self->give[4].give->power = 0x14;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[4].give, 1);
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 0.0f;
        scale.x = 2.0f;
        scale.y = 2.0f;
        scale.z = 2.0f;
        break;
    case 2:
        self->give[4].give->kind = 0x2E;
        self->give[4].give->power = 1;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[4].give, 1);
        ofs.x = 0.0f;
        ofs.y = -2.0f;
        ofs.z = 0.0f;
        scale.x = 0.3f;
        scale.y = 1.0f;
        scale.z = 0.3f;
        break;
    case 3:
        self->give[4].give->kind = 0x2F;
        self->give[4].give->power = 0x14;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[4].give, 1);
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 0.0f;
        scale.x = 2.5f;
        scale.y = 2.5f;
        scale.z = 2.5f;
        break;
    case 4:
        self->give[4].give->kind = 0x2E;
        self->give[4].give->power = 1;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[4].give, 1);
        ofs.x = 0.0f;
        ofs.y = -0.5f;
        ofs.z = 0.0f;
        scale.x = 1.0f;
        scale.y = 1.5f;
        scale.z = 1.0f;
        break;
    }
    cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[4].give, &ofs);
    ForwardEventToList_1FD820(self->give[4].give, &scale);
    VU0_SQC2_VF0_MEM(&hit, 0);
    {
        /* pos - posA, with both operands bound before the zero store, as
         * EM_VEC_SUB (0014e818.c) binds them */
        cVec *a_ = self->pos;
        cVec *b_ = &self->posA;

        VU0_SQC2_VF0_MEM(&delta, 0);
        VU0_VSUB_XYZ_MEM(&delta, 0, a_, b_);
    }
    VU0_LQC2_SQC2_MEM(4, &dir, &delta);
    hit.x = dir.x;
    hit.y = dir.y;
    hit.z = dir.z;
    cDamageGive_SetDmgGiveHitVec(self->give[4].give, &hit);
    give = self->give[4].give;
    give->unk40 = -1;
    give->unk44 = 0;
}
