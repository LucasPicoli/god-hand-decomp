/* sn-2.95.3-136 matched TU. */

#include "godhand/angle.h"
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

extern void *Getplayer(void);
extern float capVu0LengthSq(void *a0);
extern float Adjust_theta(float angle);
extern void cActionButton_set(void *a0, int a1, int a2, int a3, int t0, int t1, int t2);
extern void cOmBase_startCutTask(cOmBase *self);
extern char D_00568288;

#define SPIN_STEP       0.10471976f     /* 6 degrees a frame */
#define PROMPT_RADIUS_SQ 6.25f          /* 2.5 units */
#define PROMPT_MAX_ANGLE 1.3962634f     /* 80 degrees */

/* The object cObj_spinAndOfferCut runs on (mode 0 of D_003BDE30); its name is ours. */
typedef struct cOmCutPoint {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x602 - 0x5E0];
    short wait;                         /* 0x602 frames left in phase 2 */
} cOmCutPoint;

typedef char cOmCutPoint_wait_check[((int)&((cOmCutPoint *)0)->wait == 0x602) ? 1 : -1];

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
                /* casts: the button keeps the call and its argument as words */
                cActionButton_set(&D_00568288, 4, 0x28, 0, (int)cOmBase_startCutTask, (int)self, 0);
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
