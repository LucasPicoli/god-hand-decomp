/* sn-2.95.3-136 matched TU. */
/* C++: compiled without exceptions (-fno-exceptions); as plain C, 833 for 825 instructions. */
extern "C" {

#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/partSway.h"

/* The sway of enemies 0x250 and 0x251 (0x26F4B8); other enemies are left alone. For four pairs of
 * parts, children 8 and 10, 14 and 16, 7 and 8, 13 and 14, when both exist: rx is 0.03 times the
 * sine of minus the pitch of the second part from the first, atan2(dy, sqrt(dx * dx + dz * dz));
 * ry is 2 * (d . e - 0.5), clamped to -1..1, times -0.1 times how far the second part moved in xz,
 * where d is the second part's kept position less the first's and e is the second part's move.
 * Both kept positions are then updated. A pair with a missing part gets 0 and 0. func_00270160 gets
 * rx and ry for joints 0..2, 3..5, 6 and 7, and unk1940 is cleared. */
__attribute__((section(".text.cEm00_swayParts")))
void cEm00_swayParts(cEm00 *self)
{
    float mag[2];               /* mag[1] is stored (0x26F644) and never read */
    float rx;
    float ry;

    switch (self->emNo) {
    case 0x250:
    case 0x251:
        {
            cParts *lo;
            cParts *hi;

            rx = 0.0f;
            ry = 0.0f;
            SWAY_FETCH_PAIR(lo, hi, 8, 10);
            SWAY_PAIR(lo, hi, self->swayPos, 0, rx, ry);
            func_00270160(self, 0, rx, ry);
            func_00270160(self, 1, rx, ry);
            func_00270160(self, 2, rx, ry);
        }
        {
            cParts *lo;
            cParts *hi;

            rx = 0.0f;
            ry = 0.0f;
            SWAY_FETCH_PAIR(lo, hi, 14, 16);
            SWAY_PAIR(lo, hi, self->swayPos, 2, rx, ry);
            func_00270160(self, 3, rx, ry);
            func_00270160(self, 4, rx, ry);
            func_00270160(self, 5, rx, ry);
        }
        {
            cParts *lo;
            cParts *hi;

            rx = 0.0f;
            ry = 0.0f;
            SWAY_FETCH_PAIR(lo, hi, 7, 8);
            SWAY_PAIR(lo, hi, self->swayPos, 4, rx, ry);
            func_00270160(self, 6, rx, ry);
        }
        {
            cParts *lo;
            cParts *hi;

            rx = 0.0f;
            ry = 0.0f;
            SWAY_FETCH_PAIR(lo, hi, 13, 14);
            SWAY_PAIR(lo, hi, self->swayPos, 6, rx, ry);
            func_00270160(self, 7, rx, ry);
        }
        self->unk1940 = 0.0f;
        break;
    }
}

}
