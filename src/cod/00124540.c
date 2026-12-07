/* sn-2.95.3-136 matched TU. */
#include "godhand/cEmManage.h"
#include "godhand/cVec.h"
#include "godhand/pl00.h"
#include "godhand/vu0.h"

/* Picks the enemy the player catches (held). Unless kind is 2, func_00124C30
 * (with flag 1) first releases the held object when it should let go, and one
 * still held counts as found. Then kind selects the ranges and angles tried in
 * order. Kind 0, and any kind outside 0..5, tries a narrower set of
 * cEmManage_GetTargetNear ranges while unk5D8 is 4. Kind 2 takes the nearest
 * enemy, or another one in a wider arc when there is one. When one is found,
 * sets unk648 to 20 and returns 1; otherwise returns 0. */
__attribute__((section(".text.pl00_catchTarget")))
int pl00_catchTarget(void *obj, int kind)
{
    pl00 *self = obj;
    cVec at;

    if (kind != 2) {
        /* func_00124C30 still takes the player as char * (pl00.h). */
        func_00124C30((char *)self, 1);
        if (self->held != 0)
            goto found;
    }
    switch (kind) {
    case 0:
    default:
        if (self->unk5D8 != 4) {
            VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
            self->held = func_00291010(&D_005864F0, &at, self->base.rot.y,
                                       2.0f, 1.5707964f, 0, 0, 0);
            if (self->held != 0)
                goto found;
            VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
            self->held = func_00291010(&D_005864F0, &at, self->base.rot.y,
                                       4.0f, 0.5235988f, 0, 0, 0);
            if (self->held != 0)
                goto found;
            VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
            self->held = func_00291010(&D_005864F0, &at, self->base.rot.y,
                                       6.0f, 0.5235988f, 0, 0, 0);
            if (self->held != 0)
                goto found;
            VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
            self->held = func_00291010(&D_005864F0, &at, self->base.rot.y,
                                       4.0f, 2.3561945f, 0, 0, 0);
            if (self->held != 0)
                goto found;
            VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
            self->held = cEmManage_GetTargetNear(&D_005864F0, &at, self->base.rot.y,
                                                 3.0f, 1.0471976f, 0, 0);
        } else {
            VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
            self->held = cEmManage_GetTargetNear(&D_005864F0, &at, self->base.rot.y,
                                                 2.0f, 0.5235988f, 0, 0);
            if (self->held != 0)
                goto found;
            VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
            self->held = cEmManage_GetTargetNear(&D_005864F0, &at, self->base.rot.y,
                                                 4.0f, 0.5235988f, 0, 0);
            if (self->held != 0)
                goto found;
            VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
            self->held = cEmManage_GetTargetNear(&D_005864F0, &at, self->base.rot.y,
                                                 4.0f, 3.1415927f, 0, 0);
        }
        break;
    case 1:
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 8.0f, 0.7853982f, 0, 0, 1);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 3.0f, 1.5707964f, 0, 0, 1);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = cEmManage_GetTargetNear(&D_005864F0, &at, self->base.rot.y,
                                             3.0f, 1.5707964f, 0, 0);
        break;
    case 2: {
        cGameObj *nearest;
        cGameObj *other;

        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        nearest = cEmManage_GetTargetNear(&D_005864F0, &at, self->base.rot.y,
                                          4.0f, 0.5235988f, 0, 0);
        self->held = nearest;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        /* upcast: cGameObj derives from cObj; skip takes the base. */
        other = cEmManage_GetTargetNear(&D_005864F0, &at, self->base.rot.y,
                                        5.5f, 3.1415927f, (struct cObj *)nearest, 0);
        if (other != 0)
            self->held = other;
        break;
    }
    case 3:
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 2.0f, 0.7853982f, 0, 0, 1);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 4.0f, 3.1415927f, 0, 0, 1);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 30.0f, 3.1415927f, 0, 0, 1);
        break;
    case 4:
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 3.0f, 0.7853982f, 0, 2, 1);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 6.0f, 0.7853982f, 0, 2, 1);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 9.0f, 0.7853982f, 0, 2, 1);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 12.0f, 0.7853982f, 0, 2, 1);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 20.0f, 0.5235988f, 0, 2, 1);
        break;
    case 5:
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 2.0f, 0.5235988f, 0, 0, 0);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 4.0f, 0.5235988f, 0, 0, 0);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 4.0f, 2.3561945f, 0, 0, 0);
        break;
    }
    if (self->held == 0)
        return 0;
found: /* every clean form (if/else, break, early return) is 441 for 443 instructions */
    self->unk648 = 20;
    return 1;
}
