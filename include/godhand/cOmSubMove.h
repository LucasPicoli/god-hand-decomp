/* include/godhand/cOmSubMove.h - the step that moves a cOmSub record's object and parts, for the
 * C++ units. func_001C5F48 and func_001C7310 have the same code (0x1C6170 to 0x1C62D8 and 0x1C7394
 * to 0x1C7508). The helpers are our guess. */
#ifndef GODHAND_COMSUBMOVE_H
#define GODHAND_COMSUBMOVE_H

#include "godhand/cVecOps.h"
extern "C" {
#include "godhand/cGameObj.h"
#include "godhand/cOmSub.h"
}

/* v = v + d through the operators: retail builds the sum in one slot, copies it to a second and
 * then to v (0x1C6188 to 0x1C61C0, 0x1C73B4 to 0x1C73EC). With cVecOps.h's +=, which works on v
 * itself, func_001C5F48 is 488 instructions for 595. */
static __inline__ void cVec_moveBy(cVecOp &v, const cVec &d)
{
    v = v + d;
}

/* 1 when o's id is one of the actor ranges. */
static __inline__ int cGameObj_isActor(const cGameObj *o)
{
    int actor = 0;

    if ((cGameObj_idInRange(o, 0x100, 0x1FF) & 0xFF) ||
        (cGameObj_idInRange(o, 0x200, 0x300) & 0xFF) ||
        (cGameObj_idInRange(o, 0x300, 0x500) & 0xFF) ||
        (cGameObj_idInRange(o, 0x500, 0x600) & 0xFF)) {
        actor = 1;
    }
    return actor;
}

/* Unless the record is held, move pos and the parts by d and pass each actor among the parts its
 * new position. */
static __inline__ void cOmSub_moveBy(cOmSub *self, const cVec &d)
{
    if (!(self->flags & COMSUB_F_HOLD) && self->ent != 0) {
        /* (cVecOp *), here and below: a cVec written through its operator class. */
        cVec_moveBy(*(cVecOp *)self->pos, d);

        unsigned int i = 0;
        /* Odd: a local for the 1. Retail sets it between i and the address of the parts (0x1C6510
         * to 0x1C6518, 0x1C73F0 to 0x1C73F8). With == 1 below, the compiler sets it after both, and
         * 4 words of func_001C5F48's 595 and 2 of func_001C7310's 306 differ. */
        int yes = 1;
        for (; i < COMSUB_PART_COUNT; i++) {
            /* (cGameObj *), here and below: cOmSub.h keeps the parts as void *. */
            cGameObj *part = (cGameObj *)self->part[i];

            if (part != 0) {
                /* (cVecOp *): as above, the part's position through its operator class. */
                cVec_moveBy(*(cVecOp *)part->pos, d);
                if (cGameObj_isActor((cGameObj *)self->part[i]) == yes) {
                    cGameObj *obj = (cGameObj *)self->part[i];

                    /* (char *): the delta is in bytes. */
                    cGameObj_vt(obj)->setPos((char *)obj + cGameObj_vt(obj)->setPosDelta, obj->pos);
                }
            }
        }
    }
}

#endif /* GODHAND_COMSUBMOVE_H */
