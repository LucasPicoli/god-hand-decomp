/* sn-2.95.3-136 matched TU. */
#include "godhand/angle.h"
#include "godhand/cCamera.h"
#include "godhand/cEm00.h"
#include "godhand/cSceAtManager.h"
#include "godhand/cVec.h"
#include "godhand/gameWork.h"

#define ROOM_NO_JUMP        0x100       /* no enemy jumps in this room */
#define JUMP_FACE_LIMIT     0.5235988f  /* 30 degrees, to unk16A0 */
#define JUMP_TURN_LIMIT     0.7853982f  /* 45 degrees, to the jump's heading */
#define JUMP_PI             3.1415927f

/* Start a jump when the enemy faces unk16A0, stands in a jump point's area and faces the way that
 * jump goes. Returns 1 when the jump starts, else 0. Never in room 0x100. Enemies other than 0x220
 * to 0x222 check only one frame in eight, picked by unk17D0. func_0020F3C0 fills unk16A0 with the
 * player's position or unk16B0 (0x20F584 to 0x20F5C8), or with stored (0x20FA48). */
__attribute__((section(".text.func_0024BDA0")))
int func_0024BDA0(cEm00 *self)
{
    cVec point;
    float heading;
    float turn;

    /* emNo < 0x220 || emNo > 0x222: 93 for 95 instructions */
    switch (self->emNo) {
    case EM_NO_TWIN_A:
    case EM_NO_TWIN_B:
    case EM_NO_TWIN_C:
        break;
    default:
        if ((D_007474A0.frame & 7) != (self->unk17D0 & 7)) {
            return 0;
        }
        break;
    }
    if (D_007474A0.room == ROOM_NO_JUMP) {
        return 0;
    }
    CVEC_ZERO(point);
    turn = Turn_dest(&self->posA.x, self->rot.y, &self->unk16A0.x, JUMP_PI);
    if (absf(turn) > JUMP_FACE_LIMIT) {
        return 0;
    }
    if (!cSceAtManager_findJumpPoint(&D_005FEA60, self->pos, &point, &heading)) {
        return 0;
    }
    turn = Turn_dest_dir(self->rot.y, heading, JUMP_PI);
    turn = absf(turn); /* absf(turn) in the if instead: 1 word differs (of 95) */
    if (turn > JUMP_TURN_LIMIT) {
        return 0;
    }
    cVec_copy3(&self->unk6D0, &point);
    self->unk6E0 = heading;
    cEm00_setState(self, 0, CEM00_PHASE_JUMP, 0);
    return 1;
}
