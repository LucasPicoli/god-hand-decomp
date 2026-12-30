/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cOmBase.h"
#include "godhand/cOmHitVolume.h"
#include "godhand/cModelFn.h"
#include "godhand/vecInline.h"
#include "godhand/vu0.h"
#include "godhand/cVec.h"
#include "godhand/cDamageUnit.h"

/* Break the object apart: switch its damage volume off if it has one, hide the meshes of layer
 * 0 and show those of layer 0x40, set bit 0x2000 at 0x380 on the meshes of both (0x1B7358), hide
 * the model, let parts 1 to count - 1 build their own matrices under their parents, and
 * call func_001C3090 on pieces 0 to count - 1 with the knock-back vector scaled by 0.01,
 * its y raised by 10 * 0.01, and a zero spin. Both loops stop at the model's last part. */
__attribute__((section(".text.func_001C3540")))
void func_001C3540(cOmHitVolume *self)
{
    int frame[3];                       /* cOmBase_childAtRangeFrame's count store, sp+0 */
    cVec vel;
    cVec spin;
    int i;
    int no;

    if (self->damageTake != 0) {
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->damageTake, 0);
    }
    cOmBase_setMeshDispFromLayer(&self->base, 0, 0);
    cOmBase_setMeshDispFromLayer(&self->base, 0x40, 1);
    SetField380Bit2000ForTag_1B7300(self, 0, 0);
    SetField380Bit2000ForTag_1B7300(self, 0x40, 0);
    self->base.objFlags |= CMODEL_F_HIDDEN;
    for (i = 1; i < self->count && i < self->base.partNum; i++) {
        cOmBase_childAtRangeFrame(&self->base, frame, i, 0)->partFlags &= ~CPARTS_NO_LOCAL;
        cOmBase_childAtRangeFrame(&self->base, frame, i, 0)->partFlags &= ~CPARTS_NO_PARENT;
    }
    cModel_calcParts((cModel *)self);
    CVEC_COPY(vel, &self->base.knock);
    vec4_set_point(&spin.x, 0.0f, 0.0f, 0.0f);
    CVEC_MUL_SCALAR(vel, 0.01f);
    vel.y += 10.0f * 0.01f;             /* 0x3DCCCCCC at 0x1C36F8; 0.1f is 0x3DCCCCCD */
    for (no = 0; no < self->count && no < self->base.partNum; no++) {
        func_001C3090(self, no, &vel, &spin);
    }
}

}
