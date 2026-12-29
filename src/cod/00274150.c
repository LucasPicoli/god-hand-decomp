/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cSceAtManager.h"
#include "godhand/gameWork.h"

/* Local: 0012cae0.c declares its second argument as cVec *, which a header prototype would clash
 * with. */
extern int FindNodeByHit_2C2490(cSceAtManager *self, void *shape, float *out);

/* In rooms 0x200 and 0x204, for any enemy but 0x220 to 0x223, 0x260, 0x264, 0x265 and 0x26A
 * whose unk1734 is not positive: when a hit unit holds its position, take that unit's position as
 * walkGoal, set unk1734 to 300 and return 1. Else 0. */
__attribute__((section(".text.func_00274150")))
int func_00274150(cEm00 *self)
{
    if (D_007474A0.room != 0x200 && D_007474A0.room != 0x204) {
        return 0;
    }
    switch (self->emNo) {
    case 0x220 ... 0x223:
    case 0x260:
    case 0x264 ... 0x265:
        return 0;
    /* A second arm with the same body: with 0x26A in the arm above, 14 words of 57 differ. */
    case 0x26A:
        return 0;
    }
    if (self->unk1734 > 0.0f) {
        return 0;
    }
    if (FindNodeByHit_2C2490(&D_005FEA60, self->pos, &self->walkGoal.x) == 1) {
        self->unk1734 = 300.0f;
        return 1;
    }
    return 0;
}
