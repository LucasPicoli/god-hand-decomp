/* sn-2.95.3-136 matched TU. */
#include "godhand/cDamageUnit.h"
#include "godhand/cOmHitVolume.h"
#include "godhand/cSnd.h"
#include "godhand/cVec.h"
#include "godhand/effectPos.h"
#include "godhand/sceVu0.h"

#define HIT_EFFECT_DIST 0.2f    /* how far the effect is from the object's axis */

/* The object's position, through its method table. */
static __inline__ cVec *cOmHitVolume_lockOnPos(cOmHitVolume *self)
{
    /* the record starts with cGameObj's fields (cOmBase.h:37) */
    cGameObj *obj = (cGameObj *)self;

    /* the method takes the object, offset by getPosDelta */
    return cGameObj_vt(obj)->getPos((char *)obj + cGameObj_vt(obj)->getPosDelta);
}

/* Start the hit effect at the height of the last hit, HIT_EFFECT_DIST from the object's axis toward
 * the hit, and play the hit sound. Without a take record the hit is the origin; with the hit on the
 * axis the effect is on it too. */
__attribute__((section(".text.func_001A4010")))
void func_001A4010(cOmHitVolume *self)
{
    cVec hit;
    cVec pos;
    cVec step;
    /* here, as retail's stack has them: before hit, 133 for 129 instructions; after unit, 21 words
     * differ (of 129) */
    CVEC_TEMPS;
    cVec unit;
    cDamageTake *take;
    float dist;

    CVEC_ZERO(hit);
    take = self->damageTake;
    if (take != 0) {
        /* through pos, as retail does (0x1A4044): a direct copy is 128 for 129 instructions */
        CVEC_COPY(pos, &take->unk20);
        cVec_copy3(&hit, &pos);
    }
    cVec_set4(&pos, cOmHitVolume_lockOnPos(self)->x, hit.y, cOmHitVolume_lockOnPos(self)->z,
              1.0f);
    CVEC_ZERO(step);
    /* step = hit - pos. With CVEC_SUB(&hit, &pos) for the first two lines, 6 words differ (of 129);
     * with CVEC_SET_SUB(step, &hit, &pos) for all three, 133 for 129 instructions */
    VU0_ZERO_VSUB_XYZ_TO(&tmp_, 0, &hit, &pos);
    CVEC_COPY(ret_, &tmp_);
    cVec_copy3(&step, &ret_);
    /* step = its unit vector * HIT_EFFECT_DIST */
    cVec_unitOf(&unit, &step);
    CVEC_COPY(tmp_, &unit);
    /* set before the copy: with the constant in CVEC_MUL_SCALAR, 5 words differ (of 129) */
    dist = HIT_EFFECT_DIST;
    CVEC_COPY(unit, &tmp_);
    CVEC_MUL_SCALAR(unit, dist);
    CVEC_COPY(ret_, &unit);
    cVec_copy3(&step, &ret_);
    CVEC_ADD_TO(pos, &step);
    SetEffectPos(1, self->unk5E4, 0, &pos, 1.0f, -1);
    /* the record starts with cObj's fields (cOmBase.h:37, cObjBase.h:104) */
    cSnd_SeCall_2CBA48(&D_005FEE00, 0, 10, (struct cObj *)self, 0, 0, 0, 0);
}
