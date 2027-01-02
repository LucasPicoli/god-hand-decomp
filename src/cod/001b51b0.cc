/* sn-2.95.3-136 matched TU. */
/* C++ for cVec's operators and the vectors returned by value, which C has no form of. With
 * cVec.h's macros in plain C it is 157 instructions for 159. */
extern "C" {

#include "godhand/cOmb3.h"
#include "godhand/cEmManage.h"
#include "godhand/gameWork.h"
#include "godhand/bitWord.h"

}
#include "godhand/cVecOps.h"

extern "C" {

/* Without a node table returns 0. Else moves the position toward nodes[node] by speed, scaled by
 * the enemy speed rate and the time scale. While the XZ distance squared to the node is over
 * 1.5 * speedMax^2 it returns 0. Within it, it snaps to the node, picks the next one and returns
 * 1: with PATH_LOOP it turns round at either end, otherwise it stops at the end. */
__attribute__((section(".text.func_001B51B0")))
int func_001B51B0(cOmb3 *self)
{
    if (self->nodes != 0) {
        cVecOp dir;

        dir = cVec_unit(cVec_diff(self->nodes[self->node], *self->base.pos));
        /* (cVecOp *): it adds the operators to cVec and no members. */
        *(cVecOp *)self->base.pos += dir * (self->speed * cEmManage_GetSpeedRate(&D_005864F0)
                                            * D_007474A0.timeScale);
        float dx = self->nodes[self->node].x - self->base.pos->x;
        float dz = self->nodes[self->node].z - self->base.pos->z;

        if (dx * dx + dz * dz <= self->speedMax * self->speedMax * 1.5f) {
            cVec_copy3(self->base.pos, &self->nodes[self->node]);
            /* The bit helpers: with masks, 156 instructions for 159. */
            if (TestBit(&self->pathFlags, PATH_LOOP)) {
                if (TestBit(&self->pathFlags, PATH_REVERSE)) {
                    if (self->node == 0) {
                        self->node++;
                        ClrBit(&self->pathFlags, PATH_REVERSE);
                    } else {
                        self->node--;
                    }
                } else if (self->node == self->nodeNum - 1) {
                    self->node = self->nodeNum - 2;
                    SetBit(&self->pathFlags, PATH_REVERSE);
                } else {
                    self->node++;
                }
            } else if (TestBit(&self->pathFlags, PATH_REVERSE)) {
                if (self->node != 0) {
                    self->node--;
                }
            } else if (self->node < self->nodeNum - 1) {
                self->node++;
            }
            return 1;
        }
    }
    return 0;
}

}
