/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cMc.h"
#include "godhand/ptrVec.h"
#include "godhand/sceVu0.h"
#include "godhand/cCamera.h"
#include "godhand/capVu0.h"
#include "godhand/angle.h"
#include "godhand/cCollisionSolid.h"

#define CARRY_ID_FIRST    0x300         /* actor ids tested: 0x300..0x4FF */
#define CARRY_ID_END      0x500
#define CARRY_AHEAD       0.8f          /* the point the distance is measured from */
#define CARRY_RANGE_SQ    2.25f         /* squared XZ distance (1.5 units) */
#define CARRY_HEIGHT      0.5f
#define CARRY_ARC         1.04719758f   /* 60 degrees either side */
#define CARRY_EYE         0.5f

/* The nearest object self can pick up, or 0: one cOmBase_canCarry accepts, within 1.5 of the point
 * 0.8 ahead of self, within 0.5 of self in height and 60 degrees of its heading, and with a clear
 * line to it. The later one in the list wins a tie. Finds nothing unless self's mode is 0. */
__attribute__((section(".text.func_0012B328")))
cGameObj *func_0012B328(cGameObj *self)
{
    cVec fwd;
    cVec from;
    cVec to;
    cVec *pat;
    cGameObj **it;
    cGameObj **cur;
    cGameObj **end;
    cGameObj *obj;
    cGameObj *best;
    float bestDist;
    float dist;
    float dy;
    float t;

    cVec_zero(&fwd);
    /* the list holds object pointers as void * */
    end = (cGameObj **)D_00754C58.v->end;
    it = (cGameObj **)D_00754C58.v->begin; /* the same cast */
    best = 0;
    fwd.z = CARRY_AHEAD;
    /* cVec_zero already cleared fwd; retail stores x and y again. Without these two, 163 for
     * 165 instructions. */
    fwd.x = 0.0f;
    fwd.y = 0.0f;
    cVec_applyMatrix(&fwd, self->mtx);
    bestDist = CARRY_RANGE_SQ;
    while (it != end) {
        cur = it++;
        obj = *cur;
        if (obj->objFlags & MCOBJ_FLAG_SUSPEND)
            continue;
        if (obj->objFlags < 0)
            continue;
        if ((cGameObj_idInRange(obj, CARRY_ID_FIRST, CARRY_ID_END) & 0xFF) == 0)
            continue;
        if (!cOmBase_canCarry(obj))
            continue;
        if (self->mode != 0)
            continue;
        /* Steering: the pointer is bound here only so that the compiler keeps &fwd in a saved
         * register, as retail does from 0x12B37C on; with &fwd written in the call the code is 162
         * for 165 instructions. */
        pat = &fwd;
        /* Read through cur again, as retail does (0x12B414); with obj->pos, 164 for 165
         * instructions. */
        dist = capVu0MagnitudeSqXZ(&pat->x, &(*cur)->pos->x);
        if (bestDist < dist)
            continue;
        dy = self->pos->y - obj->pos->y;
        /* On its own line: with absf inside the test, 164 for 165 instructions. */
        dy = absf(dy);
        if (CARRY_HEIGHT < dy)
            continue;
        t = Turn_dest(&self->pos->x, self->rot.y, &obj->pos->x, 3.14159274f);
        /* inside the absf call, 1 word of 165 differs */
        t = absf(t);
        if (CARRY_ARC < t)
            continue;
        cVec_zero(&from);
        cVec_zero(&to);
        cVec_copy3(&from, &self->posA);
        cVec_copy3(&to, obj->pos);
        from.y += CARRY_EYE;
        to.y += CARRY_EYE;
        if (ChkLine(&from, &to, 0, 0, 7, 0x10, 0, 0, 0, 0, 0, 0, 1) == 0) {
            best = obj;
            bestDist = dist;
        }
    }
    return best;
}
