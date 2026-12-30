/* sn-2.95.3-136 matched TU. */

#include "godhand/angle.h"
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/player.h"
#include "godhand/capVu0.h"
#include "godhand/cCamera.h"
#include "godhand/cActionButton.h"

extern void cOmBase_startCutTask(cOmBase *self);

#define SPIN_STEP       0.10471976f     /* 6 degrees a frame */
#define PROMPT_RADIUS_SQ 6.25f          /* 2.5 units */
#define PROMPT_MAX_ANGLE 1.3962634f     /* 80 degrees */

/* Per frame: spin the object by 6 degrees. Phase 0 offers the action button
 * when the player is within 2.5 units and faces it; phase 2 counts the wait
 * down and returns to phase 0. */
__attribute__((section(".text.cObj_spinAndOfferCut")))
void cObj_spinAndOfferCut(cOmCutPoint *self)
{
    cGameObj *obj = (cGameObj *)self;   /* cast: cOmBase starts with cGameObj's fields */
    cGameObjVt *vt;
    cVec rot;

    CVEC_STORE(&rot, *cGameObj_vGetRot(obj));
    rot.y += SPIN_STEP;
    rot.y = Adjust_theta(rot.y);
    vt = cGameObj_vt(obj);
    vt->setRot((char *)obj + vt->setRotDelta, &rot);   /* (char *): the delta is in bytes */

    switch (self->base.phase) {
    case 0: {
        CVEC_TEMPS;
        cVec *plPos = cGameObj_vLockOn(Getplayer());
        cVec *pos = cGameObj_vLockOn(obj);
        cVec *toPl = &ret_;             /* CVEC_SUB's result */

        CVEC_SUB(plPos, pos);
        if (capVu0LengthSq(toPl) < PROMPT_RADIUS_SQ) {
            cVec *plAt = cGameObj_vLockOn(Getplayer());
            cVec *plRot = cGameObj_vGetRot(Getplayer());
            cVec *at = cGameObj_vLockOn(obj);

            if (Dest_ck(&plAt->x, plRot->y, &at->x, PROMPT_MAX_ANGLE) != 0) {
                /* (int): the button keeps the handler's argument as a word */
                cActionButton_set(&D_00568288, 4, 0x28, 0, cOmBase_startCutTask, (int)self, 0);
            }
        }
        break;
    }
    case 1:
        break;
    case 2:
        if (self->wait <= 0)
            self->base.phase = 0;
        self->wait--;
        break;
    }
}
