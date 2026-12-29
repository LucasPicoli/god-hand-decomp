/* sn-2.95.3-136 matched TU. */
#include "godhand/cGameObj.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cMc.h"
#include "godhand/ptrVec.h"
#include "godhand/sceVu0.h"
#include "godhand/cCamera.h"
#include "godhand/capVu0.h"
#include "godhand/angle.h"
#include "godhand/cCollisionSolid.h"

#define ITEM_ID_FIRST       0x300       /* actor ids tested: 0x300..0x4FF */
#define ITEM_ID_END         0x500
#define PICKUP_RANGE_SQ     4.0f        /* squared XZ distance (2 units) */
#define PICKUP_ABOVE        1.7f
#define PICKUP_BELOW        -0.5f
#define PICKUP_ARC          0.52359879f /* 30 degrees either side */
#define PICKUP_EYE          0.5f

/* The first weapon in the object list that self can pick up, or 0: one of the ids below, neither
 * suspended nor with objFlags negative, enabled (cOmWeapon_ckGetEnable), within 2 of self's matrix
 * origin in XZ, from 0.5 below to 1.7 above self, and with a clear line to it. A weapon with unk665
 * set has that height window 1 higher and must be within 30 degrees of self's heading. */
__attribute__((section(".text.func_0012A610")))
cOmWeapon *func_0012A610(cGameObj *self)
{
    cVec at;
    cVec *pat;
    cVec from;
    cVec to;
    cGameObj **it;
    cGameObj **cur;
    cGameObj *obj;
    cGameObj **end;
    cOmWeapon *w;
    float dy;
    float t;

    cVec_zero(&at);
    /* the list holds object pointers as void * */
    end = (cGameObj **)D_00754C58.v->end;
    it = (cGameObj **)D_00754C58.v->begin; /* the same cast */
    /* cVec_zero already cleared at; retail stores the zeros again. Without these three, 173 for
     * 177 instructions. */
    at.x = 0.0f;
    at.y = 0.0f;
    at.z = 0.0f;
    cVec_applyMatrix(&at, self->mtx);
    while (it != end) {
        cur = it++;
        obj = *cur;
        if (obj->objFlags & MCOBJ_FLAG_SUSPEND)
            continue;
        if (obj->objFlags < 0)
            continue;
        if ((cGameObj_idInRange(obj, ITEM_ID_FIRST, ITEM_ID_END) & 0xFF) == 0)
            continue;
        switch (obj->actorId) {
        case 0x361: case 0x362: case 0x363: case 0x368: case 0x36D:
        case 0x375: case 0x377: case 0x378: case 0x379: case 0x37B:
        case 0x380: case 0x390:
        case 0x3A8: case 0x3A9: case 0x3AA: case 0x3AB: case 0x3AD:
        case 0x3AE: case 0x3AF: case 0x3B4: case 0x3B7:
            /* Read through cur again, as retail does (0x12A6DC); with obj here, 176 for 177
             * instructions. */
            w = (cOmWeapon *)*cur;
            if (cOmWeapon_ckGetEnable(w) == 0)
                break;
            /* Steering: the pointer is bound here only so that the compiler keeps &at in a saved
             * register, as retail does from 0x12A640 on; with &at written in the call the code is
             * 174 for 177 instructions. */
            pat = &at;
            if (PICKUP_RANGE_SQ < capVu0MagnitudeSqXZ(&pat->x, &w->base.pos->x))
                break;
            dy = w->base.pos->y - self->pos->y;
            if (Obj1D00_GetField_665(w) != 0)
                dy -= 1.0f;
            if (PICKUP_ABOVE < dy)
                break;
            if (dy < PICKUP_BELOW)
                break;
            if (Obj1D00_GetField_665(w) != 0) {
                t = Turn_dest(&self->pos->x, self->rot.y, &w->base.pos->x, 3.1415927f);
                /* On its own line: with absf inside the test, 176 for 177 instructions. */
                t = absf(t);
                if (PICKUP_ARC < t)
                    break;
            }
            cVec_zero(&from);
            cVec_zero(&to);
            cVec_copy3(&from, self->pos);
            cVec_copy3(&to, w->base.pos);
            from.y += PICKUP_EYE;
            to.y += PICKUP_EYE;
            if (ChkLine(&from, &to, 0, 0, 7, 0x18, 0, 0, 0, 0, 0, 0, 1) == 0)
                return w;
            break;
        }
    }
    return 0;
}
