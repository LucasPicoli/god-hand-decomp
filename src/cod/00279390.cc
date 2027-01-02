/* sn-2.95.3-136 matched TU. */
/* C++ for cVec's operators, which C has no form of, and for stack slots shared between blocks
 * (off at 0x279404 and a temporary at 0x279504). With cVec.h's macros in plain C it is 185
 * instructions for 183. */
extern "C" {

#include "godhand/cGameObj.h"
#include "godhand/cEm00.h"
#include "godhand/cCamera.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/motion.h"
#include "godhand/capVu0.h"
#include "godhand/globals.h"

}
#include "godhand/cVecOps.h"

extern "C" {

/* The target is self's position, or, when the object at D_00586A7C exists and has a child 6,
 * (-0.04, 0.08, 0) through that child's matrix. Step 0 starts the motion pair at pack records
 * 0x34 and 0x38 and falls into step 1. Step 1, when that object exists, adds the offset to the
 * target times 0.1 times speedRate to self's position and turns rot.y toward the object's; then
 * func_002799B8 ends it when moveMotion returns nonzero, else the two null-speed calls run.
 * Other steps do neither. Last, when the object exists and its mode is 1 or the XZ distance
 * squared from self to the target is over 1.0, mode goes to 0 and phase to 5. */
__attribute__((section(".text.func_00279390")))
void func_00279390(cGameObj *self)
{
    /* (cGameObj *): globals.h declares it char *; retail reads its child count and rot.y. */
    cGameObj *g = (cGameObj *)D_00586A7C;
    cVecOp pos;
    cVecOp d;

    cVec_copy3(&pos, self->pos);
    if (g != 0) {
        cVecOp off(-0.04f, 0.08f, 0.0f);
        int frame[3];
        cParts *part;

        part = cGameObj_childAt(g, frame, 6);
        if (part != 0) {
            CVEC_TEMPS;

            /* Retail forms ret_'s address after the product (0x279468); with CVEC_SET_APPLY, 185
             * instructions for 183. */
            CVEC_APPLY(part->mtx, &off);
            cVec_copy3(&pos, &ret_);
        }
    }
    switch (self->step) {
    case 0:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x34), EM_RES_REC(EM_RES(self), 0x38), 5, 0.0f,
                      0, 0);
        self->step++;
        /* fall through */
    case 1:
        if (g != 0) {
            /* Retail loads self->pos once for the difference and the sum (0x2794E4); read for each,
             * 184 instructions for 183. (cVecOp *): it adds the operators to cVec, no members. */
            cVecOp &at = *(cVecOp *)self->pos;

            d = pos - at;
            at += d * 0.1f * self->speedRate;
            self->rot.y += Turn_dest_dir(self->rot.y, g->rot.y, self->speedRate * 0.09817477f);
            self->rot.y = Adjust_theta(self->rot.y);
        }
        if (moveMotion(self) != 0) {
            /* (cObj *): the record has the cObj fields. */
            func_002799B8((cObj *)self);
            return;
        }
        /* (cObjBase *): cObjBaseFn.h takes that record. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    }
    if (g != 0) {
        if (g->mode == 1 || 1.0f < capVu0MagnitudeSqXZ(&self->pos->x, &pos.x)) {
            cGameObj_setPhase(self, 0, 5, 0);
        }
    }
}

}
