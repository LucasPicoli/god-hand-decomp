/* sn-2.95.3-136 matched TU. */
/* C++: as plain C, 27 words of 234 differ. */

extern "C" {

#include "godhand/cOl21.h"
#include "godhand/cEmManage.h"
#include "godhand/cGameObj.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/pl00.h"
#include "godhand/player.h"
#include "godhand/ptrVec.h"
#include "godhand/sceVu0.h"

#define OL21_WAIT        60.0f          /* frames between two stops or starts */
#define OL21_CARRY_DIST  3.8f           /* what stands this near moves along */
#define OL21_PULL_DIST   5.3f

/* Moves the object back and forth between goal.x and end.x, and stops it for a while at start.
 * The player and the objects in the list D_00754C58 near it are carried by the same step. Once
 * per ride the player is also moved by half the distance to the object. */
__attribute__((section(".text.func_0017D798")))
void func_0017D798(cOl21 *self)
{
    cVec move;
    cGameObj *pl = Getplayer();
    float rate = cEmManage_GetSpeedRate(&D_005864F0);

    CVEC_INIT_XYZ(move, 0.0f, 0.0f, 0.0f);
    switch (self->base.phase) {
    case 0: {
        CVEC_TEMPS;
        cVec *t = &tmp_;    /* formed before the product (0x17D804); in place, 9 words differ */

        CVEC_COPY(tmp_, &self->dir);
        CVEC_MUL_SCALAR(tmp_, rate);
        /* The copy in one statement; with CVEC_COPY, which has two, 2 words differ. */
        VU0_LQC2_SQC2_MEM(4, &ret_, t);
        CVEC_FROM_RET(move);
        VU0_VADD_XYZ_IP_TO(self->base.pos, 0, &move);
        if (self->base.pos->x <= self->goal.x || self->end.x <= self->base.pos->x) {
            self->dir.x = -self->dir.x;
            self->dir.z = -self->dir.z;
        }
        self->timer -= rate;
        if (self->timer <= 0.0f) {
            float dist = self->start.x - (self->base.pos->x + self->dir.x);
            float step = self->dir.x;

            /* The bare abs.s, both after the subtraction (0x17D8E0, 0x17D8E4). With
             * __builtin_fabsf, 7 words differ. */
            FPU_ABS_S(dist);
            FPU_ABS_S(step);
            if (dist <= step) {
                self->base.phase = 1;
                self->timer = OL21_WAIT;
            }
        }
        break;
    }
    case 1:
        self->timer -= rate;
        if (self->timer <= 0.0f) {
            self->base.phase = 0;
            self->timer = OL21_WAIT;
        }
        break;
    }
    /* (pl00 *): Getplayer returns the player as a cGameObj. */
    if (Obj0000_Get_Byte_15F4_Bit7_12CEF0((pl00 *)pl)) {
        self->pulled = 0;
    } else {
        /* (cGameObj *): cOmBase begins with cGameObj's fields. */
        if (cGameObj_isWithinRangeXZ((cGameObj *)self, pl->pos, OL21_CARRY_DIST)) {
            VU0_VADD_XYZ_IP_TO(pl->pos, 0, &move);
            cVec_copy3(&pl->posA, pl->pos);
            /* (pl00 *): StoreVec3Field_12CDF0 writes the player's posA (0x12CE00). */
            StoreVec3Field_12CDF0((pl00 *)pl, &move);
        }
        if (self->pulled == 0) {
            if (cGameObj_isWithinRangeXZ((cGameObj *)self, pl->pos, OL21_PULL_DIST)) {
                cVec front;     /* never read: retail builds it all the same (0x17D9D0) */

                cVec_set4(&front, 0.0f, 0.0f, 1.0f, 1.0f);
                sceVu0ApplyMatrix(&front, self->base.mtx, &front);
                {
                    cVec ret_;
                    /* Three addresses formed together (0x17D9FC, 0x17DA00, 0x17DA04). With &ret_
                     * in place, 14 words differ. */
                    cVec *to = self->base.pos;
                    cVec *from = pl->pos;
                    cVec *diff = &ret_;

                    {
                        cVec tmp_;

                        /* CVEC_SUB_SPLIT, with the copy in one statement; with the macro, 2 words
                         * differ. */
                        VU0_SQC2_VF0_MEM(&tmp_, 0);
                        VU0_VSUB_XYZ_MEM(&tmp_, 0, to, from);
                        VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
                    }
                    {
                        cVec half;
                        cVec t;

                        CVEC_INIT_MUL_S_COPY(half, t, diff, 0.5f);
                        VU0_VADD_XYZ_IP_TO(pl->pos, 0, &half);
                    }
                }
                cVec_copy3(&pl->posA, pl->pos);
            }
            /* Set even when the player is outside OL21_PULL_DIST (sb 0x17DA98). */
            self->pulled = 1;
        }
    }
    {
        void **it;

        for (it = D_00754C58.v->begin; it != D_00754C58.v->end; it++) {
            /* (cGameObj *): the list holds void * (ptrVec.h). */
            unsigned short id = ((cGameObj *)*it)->actorId;

            if (id == 0x421 || id == ACTOR_PLAYER) {
                continue;
            }
            if (cGameObj_isWithinRangeXZ((cGameObj *)self, ((cGameObj *)*it)->pos,
                                         OL21_CARRY_DIST)) {
                VU0_VADD_XYZ_IP_TO(((cGameObj *)*it)->pos, 0, &move);
            }
        }
    }
}

}
