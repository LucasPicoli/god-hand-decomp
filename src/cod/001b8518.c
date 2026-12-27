/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cSnd.h"
#include "godhand/cObjBase.h"
#include "godhand/cOmbb.h"

extern void KillEffect(void *a0, int a1, int a2);
extern void cSnd_SeStop(void *a0, int a1);

/* SN ProDG ee-gcc 2.95.3 matched TU. */








__attribute__((section(".text.cOmbb__clearFire")))
void cOmbb__clearFire(cOmbb *self) {
    int se;
    KillEffect(self, 0, 2);
    /* (cObj *): a bomb starts with cObj's fields (cOmBase.h); SetEffect takes the base. */
    SetEffect(1, 2, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
    se = self->hissSe;
    if (se != 0) {
        cSnd_SeStop(&D_005FEE00, se);
    }
    self->hissSe = 0;
    /* (struct cObj *): the same upcast, for the sound's source. */
    cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x16, (struct cObj *)self, 0, 0, 0, 0);
    switch (cCoreSave_getGameLevel(&D_00569B70) - 1) {
    case 0:
    default: self->countdown = 450.0f; break;
    case 1: self->countdown = 350.0f; break;
    case 2: self->countdown = 250.0f; break;
    case 3: self->countdown = 250.0f; break;
    case 4: self->countdown = 150.0f; break;
    }
    self->base.mode = 0;
    self->base.step = 4;
    self->fireLit = 0;
}
