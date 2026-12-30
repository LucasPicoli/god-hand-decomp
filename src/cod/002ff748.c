/* sn-2.95.3-136 matched TU. */
#include "godhand/drawQueue.h"
#include "godhand/cFxTrail.h"
#include "godhand/espSprite.h"

/* sn-2.95.3-136 candidate. */




__attribute__((section(".text.func_002FF748")))
void func_002FF748(EspAnim *self, int a1, void *start, void *end)
{
    int mode = 2;

    if ((self->u.flags & FXTRAIL_USE_CAMERA) == 0) {
        mode = 4;
        /* (signed char): retail sign-extends the sum as a byte (0x2FF780, 0x2FF784) */
        switch ((signed char)(self->lod + 2)) {
        case 0:
            a1 = 0xC;
            break;
        case 1:
            a1 = 0xB;
            break;
        case 2:
            a1 = 0xA;
            break;
        case 3:
            a1 = 9;
            break;
        case 4:
            a1 = 8;
            break;
        case 5:
            mode = 6;
            a1 = 7;
            break;
        case 6:
            mode = 6;
            a1 = 3;
            break;
        }
    } else {
        if (a1 >= 0x3FC) {
            a1 = 0x3FC;
        }
        if (a1 < 0) {
            a1 = 0;
        }
    }
    {
        int flags = self->u.flags;

        if ((flags & 0x2000) != 0) {
            if ((flags & 0x4000) != 0) {
                mode = 3;
                a1 = 1;
            } else {
                mode = 3;
                a1 = 2;
            }
        } else if ((flags & 0x4000) != 0) {
            mode = 3;
            a1 = 5;
        }
    }
    {
        int c = self->lod;

        if (c >= 3) {
            if (c == 3) {
                mode = 6;
                a1 = 7;
            } else if (c == 4) {
                mode = 6;
                a1 = 3;
            }
        }
    }
    func_0031A650(&D_00754C80, mode, a1, start, end);
}
