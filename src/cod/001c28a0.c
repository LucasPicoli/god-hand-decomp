/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cModel.h"

/* cOmScrfix (the class table D_00429C80 holds this function, 0x429CC4), with the short at 0x610
 * that cOmBase_tickModeTableSkip381 counts down (0x1C29F0). */
typedef struct cOmScrfixSetup {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x60C - 0x5E0];
    signed char debrisCount;            /* 0x60C */
    char unk60D[3];
    short timer610;                     /* 0x610 */
} cOmScrfixSetup;

/* 1 when *lo <= *v < *hi. The pointers make retail's memory reads; by value, 62 for 75. The long
 * result gives the slt at 0x1C2908 and the andi 0xFF at 0x1C291C. */
static __inline__ long inRange(const int *v, const int *lo, const int *hi)
{
    long in = 0;

    if (*v >= *lo) {
        int below = *v < *hi;

        in = below;
    }
    return in;
}

/* Child idx, 0 when the list is shorter; *frame gets the part count. */
static __inline__ cOmBase *childAtRange(cOmBase *b, int *frame, int idx)
{
    int n = b->partNum;
    int lo = 0;

    *frame = n;
    if (inRange(&idx, &lo, &n) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* Sets the timer to 30, shows the meshes of layer 0, hides those of layer 0x40, and turns off the
 * local matrix build and the parent multiply on parts 1 to debrisCount - 1, stopping at the last
 * part the model has. Returns 1. */
__attribute__((section(".text.func_001C28A0")))
int func_001C28A0(cOmScrfixSetup *self)
{
    int i;
    int frame[3];                       /* childAtRange's dead count store, sp+0 */

    self->timer610 = 30;
    cOmBase_setMeshDispFromLayer(&self->base, 0, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 0x40, 0);
    for (i = 1; i < self->debrisCount && i < self->base.partNum; i++) {
        childAtRange(&self->base, frame, i)->partFlags |= CPARTS_NO_LOCAL;
        childAtRange(&self->base, frame, i)->partFlags |= CPARTS_NO_PARENT;
    }
    return 1;
}

