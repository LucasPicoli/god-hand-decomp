/* sn-2.95.3-136 matched TU. */
/* C++ for cVec's operators; as plain C with the CVEC macros, 303 instructions for 306. */
extern "C" {
#include "godhand/cOmSub.h"
#include "godhand/angle.h"
#include "godhand/cGameObj.h"
#include "godhand/cModelFn.h"
#include "godhand/objField.h"
}
#include "godhand/cOmSubMove.h"

/* func_001C7310 puts a move record's object and parts at the start of the walk. The helpers are our
 * guess. */

/* v = a + b and v = a - b through cVecOps.h's operators: retail builds the result in one slot,
 * copies it to a second and then to v (0x1C75BC to 0x1C75FC, 0x1C7518 to 0x1C7560). With the three
 * differences written out in place, 302 instructions for 306; with the sum, 304. */
static __inline__ void cVec_setSum(cVecOp &v, const cVec &a, const cVec &b)
{
    v = a + b;
}

static __inline__ void cVec_setDiff(cVecOp &v, const cVec &a, const cVec &b)
{
    v = cVec_diff(a, b);
}

/* v through the matrix m, worked out in a copy of v (0x1C76A8 to 0x1C76C0). */
static __inline__ cVecOp cVec_applied(const cVec &v, const float *m)
{
    cVecOp r(v);

    sceVu0ApplyMatrix(&r, m, &r);
    return r;
}

/* Unless COMSUB_F_HOLD_ROT is set, turn the entry by d, work out the object's matrices again, put
 * each part's offset from the entry through the entry's new matrix, which gives its new position,
 * and pass each actor among the parts that. */
static __inline__ void cOmSub_turnBy(cOmSub *self, const cVec &d)
{
    /* With both tests in one if, 308 instructions for 306: the flag is then turned round first. */
    if (self->flags & COMSUB_F_HOLD_ROT) {
        return;
    }
    if (self->ent != 0) {
        cVecOp rot;
        cVecOp cur;

        /* (cGameObj *), here and below: cOmSub.h keeps the entry and the parts as void *. */
        cVec_copy3(&cur, &((cGameObj *)self->ent)->rot);
        cVec_setSum(rot, cur, d);
        Adjust_theta_vec(&rot.x);
        cVec_copy3(&((cGameObj *)self->ent)->rot, &rot);
        /* (cModel *): cOmSub.h keeps the object as void *. */
        cModel_calcParts((cModel *)self->obj);

        cVecOp center;

        ForwardVec3At30_147C60(&center, ((cGameObj *)self->ent)->mtx);
        for (unsigned int i = 0; i < COMSUB_PART_COUNT; i++) {
            cGameObj *part = (cGameObj *)self->part[i];

            if (part != 0) {
                cVecOp rel;

                cVec_setDiff(rel, *part->pos, center);
                /* (cVecOp *): a cVec written through its operator class. */
                *(cVecOp *)part->pos = cVec_applied(rel, ((cGameObj *)self->ent)->mtx);
                if (cGameObj_isActor((cGameObj *)self->part[i]) == 1) {
                    cGameObj *obj = (cGameObj *)self->part[i];

                    /* (char *): the delta is in bytes. */
                    cGameObj_vt(obj)->setPos((char *)obj + cGameObj_vt(obj)->setPosDelta, obj->pos);
                }
            }
        }
    }
}

/* Move pos and the parts so that pos ends at p. With this and cOmSub_turnTo written out in
 * func_001C7310, 196 words differ. */
static __inline__ void cOmSub_moveTo(cOmSub *self, const cVec &p)
{
    if (self->ent != 0) {
        cVecOp d;

        cVec_setDiff(d, p, *self->pos);
        cOmSub_moveBy(self, d);
    }
}

/* Turn the entry and the parts so that the entry's rotation ends at r. */
static __inline__ void cOmSub_turnTo(cOmSub *self, const cVec &r)
{
    if (self->ent != 0) {
        cVecOp d;

        cVec_setDiff(d, r, ((cGameObj *)self->ent)->rot);
        cOmSub_turnBy(self, d);
    }
}

extern "C" {
/* Puts the bound object, or its child, and the record's parts at the start of the walk: startPos,
 * then startRot. COMSUB_F_HOLD leaves out the move, COMSUB_F_HOLD_ROT the turn. Does nothing when
 * nothing is bound. */
__attribute__((section(".text.func_001C7310")))
void func_001C7310(cOmSub *self)
{
    cOmSub_moveTo(self, self->startPos);
    cOmSub_turnTo(self, self->startRot);
}
}
