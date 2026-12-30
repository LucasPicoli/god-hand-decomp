/* sn-2.95.3-136 matched TU. */

#include "godhand/cOmBase.h"
#include "godhand/cOmDoor.h"

extern void cOmDoor_setObjCollision(void *self);
/* func_001BBF68 stays undeclared on purpose: an implicit int declaration keeps retail's jal slot store. */

#define DOOR_FLAG_BOX  0x2

/* Set up a door object: 1 life (0x548, 0x54A), a 1.66 by 4.47 by 0.2 box kept
 * at 0x610, its collision object, a body at 0x650 and flag bit 1 in 0x5B8.
 * Returns 1. */
__attribute__((section(".text.DoorObj_construct2")))
int DoorObj_construct2(DoorObj *self) {
    float f[8];
    float *t;
    int hp;
    float one, ca, cb, cc, cd;
    func_001B6FB8((cOmBase *)self);
    hp = 1;
    one = 1.0f;
    ca = 1.66f;
    cb = 4.47f;
    cc = 0.2f;
    cd = -0.83f;
    t = &f[4];
    f[0] = ca;
    f[1] = cb;
    f[2] = cc;
    f[4] = cd;
    f[3] = one;
    t[3] = one;
    f[5] = 0.0f;
    f[6] = 0.0f;
    self->life = hp;
    self->lifeMax = hp;
    cVec_copy3((cVec *)self->size, (cVec *)f);
    cOmDoor_setObjCollision(self);
    self->hasBody = hp;
    self->body = self->bodyRec;
    func_001BBF68(self);
    self->flags |= DOOR_FLAG_BOX;
    return 1;
}
