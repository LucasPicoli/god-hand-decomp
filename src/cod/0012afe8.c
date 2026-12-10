/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136 */
#include "godhand/pl00.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cSnd.h"
#include "godhand/capVu0.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"

void cOmWeapon_setThrowPL(cOmWeapon *self, const cVec *v);

/* The player throws weapon: from the weapon's first part toward the first
 * part of the object it holds (0.5 up) or that object's position (1.6 up),
 * at speed 0.7; holding nothing, straight ahead along its own matrix. Puts
 * the weapon at the start point and plays the two throw sounds. */
__attribute__((section(".text.pl00_throwWeapon")))
void pl00_throwWeapon(pl00 *self, cOmWeapon *weapon)
{
    int frame[4];   /* the child accessor's copy of partNum lands here */
    cVec vel;
    cVec from;
    cVec to;
    CVEC_TEMPS;
    cOmBase *part;
    int cnt;

    if (weapon == 0)
        return;
    if ((frame[0] = cnt = weapon->base.partNum) != 0)
        part = weapon->base.children[0];
    else
        part = 0;
    if (part == 0)
        return;
    CVEC_ZERO(vel);
    CVEC_ZERO(from);
    CVEC_ASSIGN(from, part->pos);
    if (self->held != 0) {
        cGameObj *held;
        cOmBase *hpart;

        CVEC_ZERO(to);
        held = self->held;
        if ((frame[0] = cnt = held->partNum) != 0)
            hpart = held->children[0];
        else
            hpart = 0;
        if (hpart != 0) {
            CVEC_ASSIGN(to, hpart->pos);
            to.y += 0.5f;
        } else {
            cGameObj *h = self->held;
            cGameObjVt *vt = cGameObj_vt(h);
            cVec *p = vt->getPos((char *)h + vt->getPosDelta);

            to.x = p->x;
            to.y = p->y;
            to.z = p->z;
            to.y += 1.6f;
        }
        {
            cVec *t_ = &tmp_;

            VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, &to, &from);
            VU0_LQC2(4, t_, 0);
            VU0_SQC2_MEM(4, &ret_, 0);
        }
        vel.x = ret_.x;
        vel.y = ret_.y;
        vel.z = ret_.z;
        cVec_unitOf(&tmp_, &vel);
        VU0_LQC2(4, &tmp_, 0);
        VU0_SQC2_MEM(4, &ret_, 0);
        vel.x = ret_.x;
        vel.y = ret_.y;
        vel.z = ret_.z;
        CVEC_MUL_SCALAR(vel, 0.7f);
    } else {
        vel.x = 0.0f;
        vel.y = 0.0f;
        vel.z = 0.7f;
        capVu0ApplyMatrixXYZ(&vel, (float *)self->base.mtx, &vel);
    }
    CVEC_PUT(weapon->base.pos, from);
    cVec_copy3(&weapon->base.posA, &from);
    cOmWeapon_setThrowPL(weapon, &vel);
    cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x12E, (cObj *)self, 0, 0, 0, 0);
    cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x104, (cObj *)self, 0, 0, 0, 0);
}
