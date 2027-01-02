/* sn-2.95.3-136 matched TU. */
#include "godhand/bitWord.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cGame.h"
#include "godhand/globals.h"

/* Whether i is a line of the path. The helpers in this file are our guess. i is long: retail
 * tests a copy of the number (0x2A7054) and indexes with the number itself (0x2A7080); as int, 109
 * for 110 instructions. The result is masked where it is used (andi 0xFF at 0x2A7068). */
static __inline__ long cGame_hasLine(cGame *self, long i)
{
    long in = 0;

    if (i >= 0) {
        in = i < self->path.lineNum;
    }
    return in;
}

/* Line i of the path, or 0 when there is none. */
static __inline__ PathLine *cGame_line(cGame *self, int i)
{
    PathLineSet *set = &self->path;

    if ((cGame_hasLine(self, i) & 0xFF) == 0)
        return 0;
    return &set->lines[i];
}

/* PathLineSet_point of the path, with the count read through the game (0x2A70B8) and the points
 * through the path (0x2A70CC). With PathLineSet_point, 17 words differ (of 110). */
static __inline__ PathLinePt *cGame_point(cGame *self, int i)
{
    PathLineSet *set = &self->path;
    long in = 0;

    if (i > -1) {
        int below = i < self->path.ptNum;

        in = below;
    }
    if ((in & 0xFF) == 0)
        return 0;
    return &set->pts[i];
}

/* Moves nextLine on by one, and from the last line to the first. The count is read through
 * the path (0x2A716C); read through self, 1 word differs (of 110). */
static __inline__ void cGame_stepLine(cGame *self)
{
    PathLineSet *set = &self->path;

    self->path.nextLine = (self->path.nextLine + 1) % set->lineNum;
}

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
