/* sn-2.95.3-136 matched TU. */
#include "godhand/bitWord.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cGame.h"
#include "godhand/globals.h"

/* Tests the next two lines of the stage path, from path.nextLine on: a line that ChkLine finds
 * blocked gets bit PATHLINE_BLOCKED_BIT, another loses it. A line without both points is skipped.
 * Does nothing while D_00747A38 has bit 0x80000 or the path has no lines. */
__attribute__((section(".text.func_002A6FF8")))
void func_002A6FF8(cGame *self)
{
    PathLineSet *set;
    PathLine *ln;
    int i;

    if (D_00747A38 & 0x80000)
        return;
    set = &self->path;
    if (set->lineNum <= 0)
        return;
    for (i = 0; i < 2; i++) {
        ln = cGame_line(self, self->path.nextLine);
        if (ln != 0 && ln->a != PATHLINE_NO_POINT && ln->b != PATHLINE_NO_POINT) {
            if (ChkLine(cGame_point(self, ln->a), cGame_point(self, ln->b), 0, 0, 1, 0x40,
                        0, 0, 0, 0, 0, 0, 1))
                /* With |= here and &= below, 109 for 110 instructions. */
                SetBit(&ln->flags, PATHLINE_BLOCKED_BIT);
            else
                ClrBit(&ln->flags, PATHLINE_BLOCKED_BIT);
        }
        cGame_stepLine(self);
    }
}
