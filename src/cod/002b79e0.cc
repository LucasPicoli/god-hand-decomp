/* sn-2.95.3-136 matched TU. */
/* C++: compiled without exceptions (-fno-exceptions); as plain C, 445 for 443 instructions. */
extern "C" {

#include "godhand/cObjSimple.h"
#include "godhand/cGameObj.h"
#include "godhand/cModel.h"
#include "godhand/partSway.h"

/* Two ring pairs: children 8 and 10 with ringPos[0..1] and limbs 0..2, then children 14 and 16
 * with ringPos[2..3] and limbs 3..5. A missing part skips the pair and the limbs get 0. lean
 * comes from the pair's slope; swing from how far the second part moved and the clamped bend.
 * The kept positions are then updated, lean and swing are halved, and swingAccum is cleared. */
__attribute__((section(".text.cObjSimple_MoveRing")))
void cObjSimple_MoveRing(cObjSimple *self)
{
    float mag[2];               /* mag[1] is stored (0x2B7B94) and never read */
    float lean;
    float swing;

    {
        cParts *lo;
        cParts *hi;

        lean = 0.0f;
        swing = 0.0f;
        SWAY_FETCH_PAIR(lo, hi, 8, 10);
        SWAY_PAIR(lo, hi, self->ringPos, 0, lean, swing);
        lean *= 0.5f;
        swing *= 0.5f;
        cObjSimple_SwingLimb(self, 0, lean, swing);
        cObjSimple_SwingLimb(self, 1, lean, swing);
        cObjSimple_SwingLimb(self, 2, lean, swing);
    }
    {
        cParts *lo;
        cParts *hi;

        lean = 0.0f;
        swing = 0.0f;
        SWAY_FETCH_PAIR(lo, hi, 14, 16);
        SWAY_PAIR(lo, hi, self->ringPos, 2, lean, swing);
        lean *= 0.5f;
        swing *= 0.5f;
        cObjSimple_SwingLimb(self, 3, lean, swing);
        cObjSimple_SwingLimb(self, 4, lean, swing);
        cObjSimple_SwingLimb(self, 5, lean, swing);
    }
    self->swingAccum = 0.0f;
}

}
