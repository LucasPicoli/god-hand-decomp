/* sn-2.95.3-136 matched TU. */
extern "C" {
#include "godhand/cOmBase.h"
#include "godhand/cModel.h"
#include "godhand/cOmHitVolume.h"
}

/* Sets the timer to 30, shows the meshes of layer 0, hides those of layer 0x40, and turns off the
 * local matrix build and the parent multiply on parts 1 to count - 1, stopping at the last
 * part the model has. Returns 1. */
__attribute__((section(".text.func_001C28A0")))
int func_001C28A0(cOmHitVolume *self)
{
    int i;

    self->timer610 = 30;
    cOmBase_setMeshDispFromLayer(&self->base, 0, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 0x40, 0);
    for (i = 1; i < self->count && i < self->base.partNum; i++) {
        cOmBase_childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_LOCAL;
        cOmBase_childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_PARENT;
    }
    return 1;
}

