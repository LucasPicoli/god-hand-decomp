/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmWeapon.h"
#include "godhand/cGameObj.h"
#include "godhand/cModelFn.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/player.h"

/* CVEC_SET_SUB of cVec.h with tmp_ zeroed in its own statement, as 0014e818.c and 00262aa8.c
 * define it: retail has the player's position in $a0 (0x1CFF48) and the address of tmp_ in $v0
 * (0x1CFF68). With CVEC_SET_SUB, 14 words differ (of 130). */
#define EM_VEC_SUB(d, a, b)                                     \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
        cVec *r_ = &ret_;                                       \
                                                                \
        VU0_SQC2_VF0_MEM(&tmp_, 0);                             \
        VU0_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                     \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
        if (&(d) != r_) {                                       \
            (d).x = ret_.x;                                     \
            (d).y = ret_.y;                                     \
            (d).z = ret_.z;                                     \
        }                                                       \
    }

/* The stack slot at sp+0x10: the child count cOmBase_childAt writes (0x1CFF14), later the unit
 * vector (0x1CFFFC). With two separate locals, 129 instructions for 130. */
union ThrowFrame {
    int count;
    cVec unit;
};

/* Let go of the weapon and send it toward the player (EmWeaponHolder_dropWeapons calls it for
 * each weapon it drops). With a holder, posA takes the holder's position. Then the weapon is
 * drawn solid, loses its holder and its fall speed. Without a collision body (child 0, tested at
 * 0x1CFF28) that is all. With one, the body is parented to the weapon with no rotation, the parts
 * are recomputed, vel becomes the unit vector from the weapon to the player, and the weapon goes
 * to mode 0, phase 0xD when alt is 0, 0xE otherwise (0x1D0058). */
__attribute__((section(".text.func_001CFE88")))
void func_001CFE88(cOmWeapon *self, int alt)
{
    cVec dir;
    union ThrowFrame f;
    CVEC_TEMPS;
    cGameObj *pl;
    cGameObj *holder;
    cOmBase *body;

    pl = Getplayer();
    CVEC_ZERO(dir);
    holder = self->parent;
    if (holder != 0) {
        cVec_copy3(&self->base.posA, holder->pos);
    }
    self->base.tint.w = 1.0f;
    self->base.objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
    self->parent = 0;
    self->fallSpeed = 0.0f;
    body = cOmBase_childAt(&self->base, &f.count, 0);
    if (body != 0) {
        /* The body's owner is its cParts parent. */
        body->parent = (struct cParts *)&self->base;
        body->rot.x = 0.0f;
        body->rot.y = 0.0f;
        body->rot.z = 0.0f;
        /* The record starts with cModel's fields (CGAMEOBJ_FIELDS). */
        cModel_calcParts((struct cModel *)self);
        EM_VEC_SUB(dir, pl->pos, self->base.pos);
        {
            /* retail holds &f.unit in a register (0x1CFF90). With cVec_copy3(&dir, u) for the
             * copy below, 5 words differ (of 130); with cVec_copy3(&dir, &f.unit) and no u, 34. */
            cVec *u = &f.unit;

            cVec_unitOf(&ret_, &dir);
            CVEC_COPY(f.unit, &ret_);
            if (&dir != u) {
                dir.x = f.unit.x;
                dir.y = f.unit.y;
                dir.z = f.unit.z;
            }
        }
        CVEC_MUL_SCALAR(dir, 1.0f);
        cVec_copy3(&self->vel, &dir);
        /* Both arms store all four state bytes: with one store and alt ? 0xE : 0xD, 4 words
         * differ (of 130); with cGameObj_setState in each arm, 2. */
        if (!alt) {
            self->base.mode = 0;
            self->base.phase = 0xD;
            self->base.step = 0;
            self->base.stepArg = 0;
        } else {
            self->base.mode = 0;
            self->base.phase = 0xE;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
    }
}
