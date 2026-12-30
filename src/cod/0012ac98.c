/* sn-2.95.3-136 matched TU. */
#include "godhand/pl00.h"
#include "godhand/cOmWeapon.h"
#include "godhand/capVu0.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"

/* The player throws the weapon in sub698 from its child part 10; returns at once when it
 * holds no weapon or has no part 10. Holding an object, it aims 1.0 above the object's
 * position, or, for ids 0x200 to 0x2FF, 0.5 above the object's first part (1.6 above its
 * position when it has none), at speed 0.7; holding nothing, it throws along its own
 * matrix (0, 0.01, 0.7). Actor 0x3AF is always thrown along (0, 0.3, 0.34). Puts the
 * weapon at the start point, throws it and clears sub698. */
__attribute__((section(".text.pl00_throwHeldWeapon")))
void pl00_throwHeldWeapon(pl00 *self)
{
    /* the child accessor's copy of partNum lands at $sp+0; size > 4 places dir at $sp+0x10 */
    int frame[3];
    cVec dir;
    cVec from;
    cVec aim;
    CVEC_TEMPS;
    cOmBase *part;
    cOmBase *body;
    cVec *p;

    if (self->sub698 == 0)
        return;
    part = cGameObj_childAt(&self->base, frame, 10);
    if (part == 0)
        return;
    CVEC_ZERO(dir);
    CVEC_ZERO(from);
    CVEC_ASSIGN(from, part->pos);
    if (self->held != 0) {
        CVEC_ZERO(aim);
        /* retail masks the 0/1 result (andi at 0x12AD3C) */
        if (!(cGameObj_idInRange(self->held, 0x200, 0x300) & 0xFF)) {
            cGameObj *h = self->held;
            cGameObjVt *vt = cGameObj_vt(h);

            /* getLockOnPos takes the object, offset by its delta */
            p = vt->getLockOnPos((char *)h + vt->getLockOnPosDelta);
            aim.x = p->x;
            aim.y = p->y;
            aim.z = p->z;
            aim.y += 1.0f;
        } else {
            body = cGameObj_childAt(self->held, frame, 0);
            if (body != 0) {
                CVEC_ASSIGN(aim, body->pos);
                aim.y += 0.5f;
            } else {
                cGameObj *h = self->held;
                cGameObjVt *vt = cGameObj_vt(h);

                /* getLockOnPos takes the object, offset by its delta */
                p = vt->getLockOnPos((char *)h + vt->getLockOnPosDelta);
                aim.x = p->x;
                aim.y = p->y;
                aim.z = p->z;
                aim.y += 1.6f;
            }
        }
        {
            /* binding &tmp_ first orders the vsub loads as retail (0x12AE18) */
            cVec *t_ = &tmp_;

            VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, &aim, &from);
            VU0_LQC2(4, t_, 0);
            VU0_SQC2_MEM(4, &ret_, 0);
        }
        dir.x = ret_.x;
        dir.y = ret_.y;
        dir.z = ret_.z;
        cVec_unitOf(&tmp_, &dir);
        VU0_LQC2(4, &tmp_, 0);
        VU0_SQC2_MEM(4, &ret_, 0);
        dir.x = ret_.x;
        dir.y = ret_.y;
        dir.z = ret_.z;
        CVEC_MUL_SCALAR(dir, 0.7f);
    } else {
        dir.x = 0.0f;
        dir.y = 0.01f;
        dir.z = 0.7f;
        capVu0ApplyMatrixXYZ(&dir, self->base.mtx, &dir);
    }
    if (self->sub698->actorId == 0x3AF) {
        dir.x = 0.0f;
        dir.y = 0.3f;
        dir.z = 0.34f;
        capVu0ApplyMatrixXYZ(&dir, self->base.mtx, &dir);
    }
    CVEC_PUT(self->sub698->pos, from);
    CVEC_PUT(&self->sub698->posA, from);
    /* sub698 stays cGameObj *: it also holds partner objects (0x390, 0x37B, 0x380, 0x3AF) */
    cOmWeapon_setThrowPL((cOmWeapon *)self->sub698, &dir);
    self->sub698 = 0;
}
