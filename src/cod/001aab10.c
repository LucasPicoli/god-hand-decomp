/* sn-2.95.3-136 */
#include "godhand/cCollisionSolid.h"
#include "godhand/cOmBase.h"
#include "godhand/cDamageUnit.h"
#include "godhand/vu0.h"
#include "godhand/cObjBase.h"
#include "godhand/cOmHitVolumeSetup.h"
#include "godhand/cOm59.h"

#define BREAK_FIRST_PIECE   6
#define BREAK_PIECE_END     15
#define BREAK_PUSH_SCALE    0.005f
#define BREAK_PUSH_LIFT     0.099999994f
#define BREAK_EFFECT        10
#define BREAK_DONE          0x80000000

typedef struct BreakFrame {
    cVec push;                          /* 0x00 */
    cVec rot;                           /* 0x10 */
} BreakFrame;

extern void func_001AA8D8(char *a0, int a1, float *a2, float *a3);

/* Break the object (a cOm59): switch its damage and collision off, scatter every piece
 * along the knock vector and start the break effect. */
__attribute__((section(".text.func_001AAB10")))
void func_001AAB10(cOm59 *self)
{
    BreakFrame f __attribute__((aligned(16)));
    unsigned int i;

    /* casts: a give and a take share cDamageUnit's head */
    if (self->give != 0) {
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give, 0);
    }
    if (self->take != 0) {
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->take, 0);
    }
    /* (int): signed masks; on the unsigned flags the code differs from retail */
    if (self->coll[0] != 0) {
        self->coll[0]->flags = (int)self->coll[0]->flags & ~1;
    }
    if (self->coll[1] != 0) {
        self->coll[1]->flags = (int)self->coll[1]->flags & ~1;
    }
    if (self->coll[2] != 0) {
        self->coll[2]->flags = (int)self->coll[2]->flags & ~1;
    }
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
    VU0_LQC2(4, &self->base.knock, 0);
    VU0_SQC2(4, &f, 0);
    cVec_set4(&f.rot, 0.0f, 0.0f, 0.0f, 1.0f);
    VU0_VSCALE_XYZ_MEM(&f, 0, BREAK_PUSH_SCALE);
    f.push.y += BREAK_PUSH_LIFT;
    for (i = BREAK_FIRST_PIECE; i < BREAK_PIECE_END && self->base.partNum != i; i++) {
        func_001AA8D8((char *)self, i, &f.push.x, &f.rot.x);
    }
    SetEffect(1, BREAK_EFFECT, (cObj *)self, 0, BREAK_EFFECT, (cObj *)self);
    self->killFlags |= BREAK_DONE;
}
