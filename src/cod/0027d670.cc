/* sn-2.95.3-136 matched TU. */
/* C++: plain C is 293 for 286 instructions, and the scale helper takes a reference. */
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

/* v *= s. With s by value, 292 for 286 instructions. */
static __inline__ void vec_scale(cVec *v, const float &s)
{
    CVEC_MUL_SCALAR(*v, s);
}

/* Throw a cOmbe from this enemy. side 0 aims at the player; side 1 aims near him.
 * The held object at gotoFlags, when it has a child, is the launch point. */
__attribute__((section(".text.func_0027D670")))
void func_0027D670(cEm00 *self, int side, int unused)
{
    cVec pos;
    cVec speed;
    cVec aim;
    cVec target;
    cGameObj *obj;
    int type;

    obj = CreateObj(0x3BE, 0xFFFF);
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
            if (self->gotoFlags != 0) {
                /* (cGameObj *): gotoFlags holds the held object's pointer (0x27D740). */
                part = cGameObj_childAt((cGameObj *)self->gotoFlags, frame, 0);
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
            if (self->gotoFlags != 0) {
                /* (cGameObj *): gotoFlags holds the held object's pointer (0x27D8C0). */
                part = cGameObj_childAt((cGameObj *)self->gotoFlags, frame, 0);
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
    cGameObj_vt(obj)->initial((char *)obj + cGameObj_vt(obj)->initialDelta);
    cVec_copy3(obj->pos, &pos);
    cVec_copy3(&obj->posA, obj->pos);
    vec3_set(&obj->rot.x, 0.0f, 0.0f, 0.0f);
    /* (cOmbe *): CreateObj returns the new object, and kind 0x3BE is a cOmbe.
     * (cGameObj *): cEm00 starts with cGameObj's fields. */
    cOmbe_SetSpeed((cOmbe *)obj, (cGameObj *)self, &speed, type);
}
}
