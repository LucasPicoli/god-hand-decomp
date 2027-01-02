/* sn-2.95.3-136 matched TU. */
/* C++: cVec's constructors and operator=; retail forms &dest once and keeps it (0x26E890). */
extern "C" {
#include "godhand/cEm00.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"
#include "godhand/rand.h"
}
#include "godhand/cVecCtor.h"

/* For enemy 0x211 within 4 of the player and without bit 0x20 of emFlags2: sends it toward the
 * one of two fixed points farther from the player on the ground plane, moved up to 6 in x and z,
 * and returns 1. Otherwise returns 0. */
__attribute__((section(".text.func_0026E7D8")))
int func_0026E7D8(cEm00 *self)
{
    /* ^, as the other enemy number tests in main; != gives li and bne (0x26E7FC). */
    if ((self->emNo ^ EM_NO_WEAPON_HOLDER) != 0) {
        return 0;
    }
    if (self->playerDist > 16.0f) {
        return 0;
    }
    if (self->emFlags2 & 0x20) {
        return 0;
    }

    cVecCtor spot[2] = { cVecCtor(-0.5f, 0.0f, -11.0f), cVecCtor(-1.8f, 0.0f, -32.0f) };
    cVecCtor dest;
    dest = spot[0];
    float far = 0.0f;

    for (unsigned int i = 0; i < 2; i++) {
        float d = distSqXZ(Getplayer()->pos, &spot[i]);
        if (!(d < far)) {
            far = d;
            dest = spot[i];
        }
    }
    dest.x += fRand1_1() * 6.0f;
    dest.z += fRand1_1() * 6.0f;
    cEm00_setGoto(self, &dest, 0xE, 1, 120.0f);
    return 1;
}
