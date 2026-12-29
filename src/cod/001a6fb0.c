/* sn-2.95.3-136 matched TU. */

#include "godhand/partSpringObj.h"

/* 1 when *lo <= *v < *hi. Pointer parameters: by value, 69 for 73 instructions. */
static __inline__ long inRange(const int *v, const int *lo, const int *hi)
{
    long in = 0;

    if (*v >= *lo) {
        int below = *v < *hi;

        in = below;
    }
    return in;
}

/* cOmBase_childAtIdx with its range test through inRange, which keeps the lower bound 0 in a
 * register, as in retail (with cOmBase_childAtIdx: 69 instructions for 73). *frame gets the part
 * count. */
static __inline__ cOmBase *childAtInRange(cOmBase *b, int *frame, int idx)
{
    int n;
    int lo = 0;

    *frame = n = b->partNum;
    if (inRange(&idx, &lo, &n) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* For each of parts 1 to 31 that exists: take the change of its anchor's z
 * since prevZ as its velocity and save z in prevZ; take 0.1 off the velocity
 * when z is above 0, add 0.1 when below; add the velocity to z, then set z to
 * 0 and clear the part's unk748 byte. Then sets unk748[0] and unk768. */
__attribute__((section(".text.func_001A6FB0")))
void func_001A6FB0(PartSpringObj *self)
{
    unsigned int i;
    int frame[3];                       /* dead part-count store; as one int: 69 for 73 */
    cOmBase *p;

    /* unsigned: retail tests with sltiu (int: 1 word differs). */
    for (i = 1; i < 32; i++) {
        p = childAtInRange(&self->base, frame, i);
        if (p != 0) {
            self->velZ[i] = p->anchor->z - self->prevZ[i];
            self->prevZ[i] = p->anchor->z;
            if (p->anchor->z > 0.0f) {
                self->velZ[i] -= 0.1f;
            }
            if (p->anchor->z < 0.0f) {
                self->velZ[i] += 0.1f;
            }
            /* Retail stores the sum, then overwrites it with 0. */
            p->anchor->z += self->velZ[i];
            p->anchor->z = 0.0f;
            self->unk748[i] = 0;
        }
    }
    self->unk748[0] = 1;
    self->unk768 = 1;
}

