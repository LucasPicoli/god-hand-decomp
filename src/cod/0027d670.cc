/* sn-2.95.3-136 matched TU. */
/* C++: compiled without exceptions (-fno-exceptions); as plain C, 293 for 286 instructions,
 * and the scale helper takes a reference. */
extern "C" {
#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/player.h"
#include "godhand/cOmbe.h"
#include "godhand/cCoreSave.h"
#include "godhand/cVec.h"
#include "godhand/rand.h"
#include "godhand/vecInline.h"
#include "godhand/sceVu0.h"

#define EM_THROWN_KIND 0x3BE            /* CreateObj kind of the thrown object (cOmbe) */

/* v *= s. With s by value, 292 for 286 instructions. */
static __inline__ void vec_scale(cVec *v, const float &s)
{
    CVEC_MUL_SCALAR(*v, s);
}

/* Called from func_0027C2B8 (jal at 0x27C43C).
 * Throw a cOmbe from this enemy. side 0 aims at the player; side 1 aims near him.
 * The held object at heldObj, when it has a child, is the launch point. */
__attribute__((section(".text.cEm00_throwHeld")))
void cEm00_throwHeld(cEm00 *self, int side, int unused) /* not read; callers pass 0 (0010f4b8.c) */
{
    cVec pos;
    cVec speed;
    cVec aim;
    cVec target;
    cGameObj *obj;
    int type;

    obj = CreateObj(EM_THROWN_KIND, 0xFFFF);
    if (obj == 0) {
        return;
    }
    CVEC_ZERO(pos);
    CVEC_ZERO(speed);
    CVEC_ZERO(aim);
    CVEC_ZERO(target);
    cVec_copy3(&target, Getplayer()->pos);
    target.y += 1.3f;
    speed.x = 0.0f;
    speed.y = 0.0f;
    switch (side) {
    case 0:
    default: {
        cVec *unit;
        {
            int frame[3];
            cParts *part;

            pos.x = 0.0f;
            pos.y = 1.3f;
            pos.z = 0.3f;
            cVec_applyMatrix(&pos, self->mtx);
            if (self->heldObj != 0) {
                part = cGameObj_childAt(self->heldObj, frame, 0);
                if (part != 0) {
                    pos.x = 0.0f;
                    pos.y = 0.0f;
                    pos.z = 0.8f;
                    cVec_applyMatrix(&pos, part->mtx);
                }
            }
            {
                CVEC_TEMPS;
                /* Retail forms this address before the subtract and keeps it in $s1 (0x27D798).
                 * Without the pointer, 9 words differ (of 286). */
                unit = &ret_;
                CVEC_INIT_SUB(ret_, &target, &pos);
                cVec_copy3(&aim, &ret_);
            }
        }
        {
            CVEC_TEMPS;
            /* The copy reads the unit through this pointer (0x27D834). */
            unit = &tmp_;
            cVec_unitOf(&tmp_, &aim);
            CVEC_COPY(ret_, unit);
            speed.x = ret_.x;
            speed.y = ret_.y;
            speed.z = ret_.z;
        }
        if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
            vec_scale(&speed, 1.3f);
        } else {
            vec_scale(&speed, 1.0f);
        }
        type = 0xF;
        break;
    }
    case 1: {
        {
            int frame[3];
            cParts *part;

            pos.x = 0.0f;
            pos.y = 1.3f;
            pos.z = 0.3f;
            cVec_applyMatrix(&pos, self->mtx);
            if (self->heldObj != 0) {
                part = cGameObj_childAt(self->heldObj, frame, 0);
                if (part != 0) {
                    pos.x = 0.0f;
                    pos.y = 0.0f;
                    pos.z = 0.8f;
                    cVec_applyMatrix(&pos, part->mtx);
                }
            }
        }
        target.x += fRand1_1();
        target.y += fRand1_1();
        target.z += fRand1_1();
        {
            CVEC_TEMPS;
            CVEC_INIT_SUB(ret_, &target, &pos);
            /* cVec_copy3 of two locals: the self-check folds away, as retail does. */
            cVec_copy3(&aim, &ret_);
        }
        {
            CVEC_TEMPS;
            cVec_unitOf(&tmp_, &aim);
            CVEC_COPY(ret_, &tmp_);
            speed.x = ret_.x;
            speed.y = ret_.y;
            speed.z = ret_.z;
        }
        if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
            vec_scale(&speed, 0.8f);
        } else {
            vec_scale(&speed, 0.6f);
        }
        type = 0xE;
        break;
    }
    }
    /* The vtable holds a delta and a function; this is the object plus that delta. */
    cGameObj_vt(obj)->initial((char *)obj + cGameObj_vt(obj)->initialDelta);
    cVec_copy3(obj->pos, &pos);
    cVec_copy3(&obj->posA, obj->pos);
    vec3_set(&obj->rot.x, 0.0f, 0.0f, 0.0f);
    /* (cOmbe *): CreateObj returns the new object, and kind EM_THROWN_KIND is a cOmbe.
     * (cGameObj *): cEm00 starts with cGameObj's fields. */
    cOmbe_SetSpeed((cOmbe *)obj, (cGameObj *)self, &speed, type);
}
}
