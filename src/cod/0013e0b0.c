/* sn-2.95.3-136 matched TU. */
#include "godhand/cIDTimedSet.h"

/* Both tables have six entries; they need const to match (27 of 108 words differ without it). */
extern const unsigned short D_0041E010[];
extern const float D_0041DFF8[];

/* Step each of the eight displays whose timer runs: collect its eleven entries, raise entry 0's
 * posY by the slope of the D_0041DFF8 curve from point j to j + 1, where j is the first
 * D_0041E010 entry above the timer (at most 4), move the display and advance the timer. A display
 * whose timer is -1 is skipped. */
__attribute__((section(".text.func_0013E0B0")))
void func_0013E0B0(cIDTimedSet *self)
{
    unsigned short i;
    unsigned short j;
    cIDBaseEnt *ent;

    for (i = 0; i < IDTIMEDSET_NUM; i++) {
        if (self->timer[i] == -1)
            continue;
        for (j = 0; j < IDTIMEDSET_WORK_NUM; j++)
            self->work[j] = cIDBase_getIDWork(&self->sub[i].id, j);
        ent = self->work[0];
        for (j = 0; j < 4; j++) {
            if (self->timer[i] < D_0041E010[j])
                break;
        }
        /* cast: the step between two frame counts, to divide by */
        ent->posY += (D_0041DFF8[j + 1] - D_0041DFF8[j]) /
                     (float)(D_0041E010[j + 1] - D_0041E010[j]);
        cIDBase_move(&self->sub[i].id);
        self->timer[i]++;
    }
}
