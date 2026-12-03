/* sn-2.95.3-136 matched TU. */
#include "godhand/cDamageUnit.h"
#include "godhand/cOmBase.h"
#include "godhand/cOmFadeProp.h"

extern void cOmBase_setMeshColorFromLayer(void *model, int layer, float r, float g, float b);
extern void cOmBase_setMeshAlphaFromLayer(void *model, int layer, float alpha);

/* Update the prop's meshes. State 0: layer 1 while not active, else layer 2,
 * 3 or 4 by the damage taken (below 20, below 40, more), or layer 5 tinted
 * red once HP is 0. State 1 fades from layer 1 to layer 2 and, at alpha 1,
 * sets active and turns the damage unit on. State 2 fades back from layer 2
 * to layer 1 and, at alpha 1, clears active. Layers 2 to 4 get the HP tint,
 * from blue at full HP through green (at 70%) to red. */
__attribute__((section(".text.func_001AC370")))
void func_001AC370(cOmFadeProp *self)
{
    switch (self->state) {
    case 0:
        if (self->active == 0) {
            cOmBase_setMeshDispFromLayer(&self->base, 1, 1);
            cOmBase_setMeshDispFromLayer(&self->base, 2, 0);
            cOmBase_setMeshDispFromLayer(&self->base, 3, 0);
            cOmBase_setMeshDispFromLayer(&self->base, 4, 0);
            cOmBase_setMeshDispFromLayer(&self->base, 5, 0);
        } else {
            cOmBase_setMeshDispFromLayer(&self->base, 1, 0);
            if (self->base.hp > 0) {
                if (self->damageTaken < 20) {
                    cOmBase_setMeshDispFromLayer(&self->base, 2, 1);
                    cOmBase_setMeshDispFromLayer(&self->base, 3, 0);
                    cOmBase_setMeshDispFromLayer(&self->base, 4, 0);
                    cOmBase_setMeshDispFromLayer(&self->base, 5, 0);
                } else if (self->damageTaken < 40) {
                    cOmBase_setMeshDispFromLayer(&self->base, 2, 0);
                    cOmBase_setMeshDispFromLayer(&self->base, 3, 1);
                    cOmBase_setMeshDispFromLayer(&self->base, 4, 0);
                    cOmBase_setMeshDispFromLayer(&self->base, 5, 0);
                } else {
                    cOmBase_setMeshDispFromLayer(&self->base, 2, 0);
                    cOmBase_setMeshDispFromLayer(&self->base, 3, 0);
                    cOmBase_setMeshDispFromLayer(&self->base, 4, 1);
                    cOmBase_setMeshDispFromLayer(&self->base, 5, 0);
                }
            } else {
                cOmBase_setMeshDispFromLayer(&self->base, 2, 0);
                cOmBase_setMeshDispFromLayer(&self->base, 3, 0);
                cOmBase_setMeshDispFromLayer(&self->base, 4, 0);
                cOmBase_setMeshDispFromLayer(&self->base, 5, 1);
                cOmBase_setMeshColorFromLayer(&self->base, 5, 0.8f, 0.2f, 0.2f);
            }
        }
        break;
    case 1:
        cOmBase_setMeshDispFromLayer(&self->base, 1, 1);
        cOmBase_setMeshDispFromLayer(&self->base, 2, 1);
        cOmBase_setMeshDispFromLayer(&self->base, 3, 0);
        cOmBase_setMeshDispFromLayer(&self->base, 4, 0);
        cOmBase_setMeshDispFromLayer(&self->base, 5, 0);
        self->alpha += 0.05f;
        if (self->alpha >= 1.0f) {
            self->alpha = 1.0f;
            self->active = 1;
            if (self->take != 0) {
                /* (cDamageUnit *): an upcast; cDamageTake starts with its fields */
                cDamageUnit_SetDamageCollActive((cDamageUnit *)self->take, 1);
            }
            self->state = 0;
        }
        cOmBase_setMeshAlphaFromLayer(&self->base, 1, 1.0f - self->alpha);
        cOmBase_setMeshAlphaFromLayer(&self->base, 2, self->alpha);
        break;
    case 2:
        cOmBase_setMeshDispFromLayer(&self->base, 1, 1);
        cOmBase_setMeshDispFromLayer(&self->base, 2, 1);
        cOmBase_setMeshDispFromLayer(&self->base, 3, 0);
        cOmBase_setMeshDispFromLayer(&self->base, 4, 0);
        cOmBase_setMeshDispFromLayer(&self->base, 5, 0);
        self->alpha += 0.02f;
        if (self->alpha >= 1.0f) {
            self->alpha = 1.0f;
            self->active = 0;
            self->state = 0;
        }
        cOmBase_setMeshAlphaFromLayer(&self->base, 1, self->alpha);
        cOmBase_setMeshAlphaFromLayer(&self->base, 2, 1.0f - self->alpha);
        break;
    }

    {
        float r = (float)self->base.hp / (float)self->base.hpMax;

        if (r >= 0.7f) {
            float g;
            float b;

            r = (1.0f - r) / 0.3f;
            g = r * 0.8f + 0.2f;
            b = 1.0f - g;
            cOmBase_setMeshColorFromLayer(&self->base, 2, 0.2f, g, b);
            cOmBase_setMeshColorFromLayer(&self->base, 3, 0.2f, g, b);
            cOmBase_setMeshColorFromLayer(&self->base, 4, 0.2f, g, b);
        } else {
            float cr;
            float g;

            r = (0.7f - r) / 0.7f;
            cr = r * 0.8f + 0.2f;
            g = 1.0f - cr;
            cOmBase_setMeshColorFromLayer(&self->base, 2, cr, g, 0.2f);
            cOmBase_setMeshColorFromLayer(&self->base, 3, cr, g, 0.2f);
            cOmBase_setMeshColorFromLayer(&self->base, 4, cr, g, 0.2f);
        }
    }
}
