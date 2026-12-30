/* sn-2.95.3-136 matched TU. */
#include "godhand/angle.h"
#include "godhand/capVu0.h"
#include "godhand/espSys.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"
#include "godhand/sceVu0.h"

__attribute__((section(".text.func_002FD530")))
void func_002FD530(EspAnim *self)
{
    cVec rot;
    cVec speed;

    func_002B62F8(&rot, (char *)self);
    cVec_set4(&speed, self->rotSpeed[0], self->rotSpeed[1], self->rotSpeed[2], 1.0f);
    if ((!(self->data->flags & ESP_DATA_PAUSE) && (self->u.byte[1] & ESP_ANIM_CLOCK_B1))
        || (GAMEWORK_AT(flags5E4) & 0x20000)) {
        sceVu0ScaleVector(&speed, &speed, D_00741DC0 * D_00747A14);
    }
    capVu0AddVectorXYZ(&rot, &rot, &speed);
    Adjust_theta_vec(&rot.x);
    func_002B6230((char *)self, &rot.x);
}
