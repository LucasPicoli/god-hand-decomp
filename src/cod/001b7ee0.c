/* sn-2.95.3-136 matched TU. */

#include "godhand/angle.h"
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/player.h"
#include "godhand/capVu0.h"
#include "godhand/cActionButton.h"

__attribute__((section(".text.func_001B7EE0")))
void func_001B7EE0(void *a0, float dist) {
    cGameObj *self = a0;
    /* unsigned: retail zero-extends the word (lwu at 0x1B7EFC) */
    long flag = (unsigned int)((cOmBase *)a0)->flags0;

    if (((flag >> 1) & 1) == 0) {
        CVEC_TEMPS;
        cVec *plPos = cGameObj_vLockOn(Getplayer());
        cVec *pos = cGameObj_vGetPos(self);

        CVEC_SUB(plPos, pos);
        if (capVu0LengthSq(&ret_) < dist * dist) {
            cVec *plAt = cGameObj_vLockOn(Getplayer());
            cVec *plRot = cGameObj_vGetRot(Getplayer());
            cVec *at = cGameObj_vGetPos(self);

            if (Dest_ck(&plAt->x, plRot->y, &at->x, 1.3089969f) != 0) {
                cActionButton_set(&D_00568288, 3, 0x1B, 0x12, 0, 0, 0);
            }
        }
    }
}
