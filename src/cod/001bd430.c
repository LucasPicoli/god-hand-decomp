/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmDoor.h"
#include "godhand/criStm.h"
#include "godhand/cGrid.h"

/* Empties the contact list. Written out in func_001BD430, 54 for 55 instructions. */
static __inline__ void cCollisionScrollSolid_clearIds(cCollisionScrollSolid *coll)
{
    func_003A52F0(coll->ids, 0, sizeof(coll->ids));
    coll->idNum = 0;
}

/* Takes the first contact of the door's collision that is an actor of id 0x100..0x1FE or
 * 0x200..0x2FF as toucher and counts a frame; with other contacts only, keeps both. Clears both
 * when there is no collision or the contact list is empty. A collision's list is then emptied. */
__attribute__((section(".text.func_001BD430")))
void func_001BD430(cOmDoor *self)
{
    cCollisionScrollSolid *coll = self->collision;
    unsigned int i;
    cGameObj **ids;    /* without this, 54 for 55 instructions */

    if (coll != 0) {
        ids = coll->ids;
        if (ids[0] != 0) {
            /* reading coll->idNum in the loop test: 4 words differ (of 55) */
            unsigned int num = coll->idNum;

            for (i = 0; i < num; i++) {
                if (cGameObj_idInRange(ids[i], 0x100, 0x1FF) == 1
                    || cGameObj_idInRange(ids[i], 0x200, 0x300) == 1) {
                    self->toucher = ids[i];
                    self->touchTime++;
                    break;
                }
            }
        } else {
            self->toucher = 0;
            self->touchTime = 0;
        }
        cCollisionScrollSolid_clearIds(self->collision);
    } else {
        self->toucher = 0;
        self->touchTime = 0;
    }
}

