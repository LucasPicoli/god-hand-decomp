/* sn-2.95.3-136 matched TU. */
/* C++ (-fno-exceptions): the easing is written with cVec's operators. Retail builds each result in
 * one shared temporary and copies it out (0x2F6818, 0x2F6878). */
extern "C" {

#include "godhand/cFxTrail.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cOmBase.h"

}

#include "godhand/cVecOps.h"

/* Child i of o, or 0. A function of its own: retail keeps the part count of this lookup at sp+0
 * (0x2F69B8) and that of the next one at sp+0x10 (0x2F69EC). With cOmBase_childAt
 * called in the test, 248 for 236 instructions. */
static inline cParts *ownerPart(cOmBase *o, int i)
{
    int frame[3];

    return cOmBase_childAt(o, frame, i);
}

/* The per-frame update of a trail bound to a part of its owner: moves both edges' points one step
 * along the trail (all the way when rate is 1, else by rate). The first edge then starts at the
 * trail's own position. The second starts at the trail's position moved by offset (func_002F6258)
 * when part is 0, else at the owner's part partIdx, or at the owner itself when it has no such
 * part.
 * Last, every point but the last gets z FXTRAIL_FAR_Z, unless FXTRAIL_USE_CAMERA is set.
 * The (cVecOp *) casts are for the operators: the points are plain cVec in the header, which C
 * files use. The (cOmBase *) casts: the owner is a game object, of which FxTrailOwner names only
 * the fields the draw reads. */
__attribute__((section(".text.func_002F6740")))
void func_002F6740(cFxPartTrail *self)
{
    ScrollObj_advanceScroll(&self->base);
    if (self->rate == 1.0f) {
        int i;

        for (i = self->base.segNum - 1; i > 0; i--) {
            cVec_copy3(&self->base.pts[i], &self->base.pts[i - 1]);
            cVec_copy3(&self->base.pts2[i], &self->base.pts2[i - 1]);
        }
    } else {
        int i;

        for (i = self->base.segNum - 1; i > 0; i--) {
            cVecOp *pts = (cVecOp *)self->base.pts;     /* for the operators */
            cVecOp *pts2;

            pts[i] = pts[i] + (pts[i - 1] - pts[i]) * self->rate;
            pts2 = (cVecOp *)self->base.pts2;           /* for the operators */
            pts2[i] = pts2[i] + (pts2[i - 1] - pts2[i]) * self->rate;
        }
    }
    {
        cVec at;

        StoreVecFromFieldB0_2B6160(&at, self);
        cVec_copy3(self->base.pts, &at);
    }
    if (self->part == 0) {
        cVec at;

        func_002F6258(&at, self, &self->offset);
        cVec_copy3(self->base.pts2, &at);
    } else {
        /* partIdx and the owner are read again for the second lookup (0x2F69DC, 0x2F69E0). */
        if (self->partIdx >= 0
            && ownerPart((cOmBase *)self->base.owner, self->partIdx) != 0) {
            cVec at;
            int frame[3];
            cParts *part = cOmBase_childAtIdx((cOmBase *)self->base.owner, frame, self->partIdx);

            cVec_set4(&at, part->mtx[12], part->mtx[13], part->mtx[14], 1.0f);
            cVec_copy3(self->base.pts2, &at);
        } else {
            cOmBase *o = (cOmBase *)self->base.owner;
            cVec at;

            cVec_set4(&at, o->mtx[12], o->mtx[13], o->mtx[14], 1.0f);
            cVec_copy3(self->base.pts2, &at);
        }
    }
    if ((self->base.flags & FXTRAIL_USE_CAMERA) == 0) {
        int i;

        for (i = 0; i < self->base.segNum - 1; i++) {
            self->base.pts[i].z = FXTRAIL_FAR_Z;
            self->base.pts2[i].z = FXTRAIL_FAR_Z;
        }
    }
}
