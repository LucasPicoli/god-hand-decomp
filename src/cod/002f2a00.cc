/* sn-2.95.3-136 matched TU. */
/* C++ for the stack slots its blocks share: as C, 22 words differ (of 360). */

extern "C" {

#include "godhand/espSweep.h"
#include "godhand/rand.h"
#include "godhand/cCamera.h"
#include "godhand/mtx.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"

#define SWEEP_PI        3.14159274f
#define SWEEP_TURN      6.28318548f

/* The offset on the ring, turned. The helper is our guess: with the call in place, 368
 * instructions for 360 (retail keeps &p in $s7, 0x2F2A84, and still forms &p and mtx again at the
 * call, 0x2F2BB4 and 0x2F2BB8). */
static __inline__ void ringOffset(cVec *out, float (*m)[4], cVec *v)
{
    sceVu0ApplyMatrix(out, m, v);
}

/* The move method of a sweep node. Every step sets the node's translation and calls its lock-on
 * hook, and at the end the node is put back where it was. shape 0 turns the node's offset from
 * center round in num steps: axis 0 about y, axis 1 about z from the node's world y rotation, any
 * other axis does nothing. Each step also moves it up or down by a random amount up to height.
 * random 1 gives a random start angle and random steps. Any other shape is a line: num equal
 * steps from pos - extent to pos + extent. */
__attribute__((section(".text.EspSweepNode_move")))
void EspSweepNode_move(EspSweepNode *self)
{
    if (self->shape == 0) {
        if (self->axis == 0) {
            cVec pos = func_002B6310(&self->anim.base);
            cVec dir;

            /* tmp_ has a block of its own, so p takes its stack slot (0x2F2A5C, 0x2F2A7C). With
             * one tmp_ for the whole function, 205 words differ (of 360). */
            {
                cVec tmp_;

                CVEC_INIT_SUB_SPLIT_COPY(dir, tmp_, &pos, &self->center);
            }
            {
                cVec p;
                float mtx[4][4];
                cVec rot;
                cVec np;
                unsigned int seed;
                float phase;
                float step;
                unsigned int i;

                CVEC_ZERO(p);
                seed = self->seed;
                phase = 0.0f;
                if (self->random == 1) {
                    phase += func_0031D108(&seed) * SWEEP_PI;
                }
                cVec_set4(&rot, 0.0f, phase, 0.0f, 1.0f);
                step = SWEEP_TURN / self->num;
                for (i = 0; i < self->num; i++) {
                    MtxInitRotVec(mtx[0], &rot, 0);
                    mtx[3][1] = self->height * func_0031D108(&seed); /* a random y offset */
                    if (self->random == 1) {
                        rot.y += func_0031D108(&seed) * SWEEP_PI;
                    } else {
                        rot.y += step;
                    }
                    rot.y = Adjust_theta(rot.y);
                    ringOffset(&p, mtx, &dir);
                    CVEC_INIT_ADD_ASSIGN(np, p, &self->center);
                    cNode_setLocalTranslation(&self->anim.base, &np);
                    /* cast: the hook is LinkObj's, and the node is seen as one */
                    LinkObj_callLockOn((LinkObj *)self);
                }
                cVec_copy4(&np, &pos);
                cNode_setLocalTranslation(&self->anim.base, &np);
            }
        } else if (self->axis == 1) {
            cVec pos = func_002B6310(&self->anim.base);
            cVec dir;

            {
                cVec tmp_;

                CVEC_INIT_SUB_SPLIT_COPY(dir, tmp_, &pos, &self->center);
            }
            {
                cVec p;
                float mtx[4][4];
                cVec rot;
                cVec np;
                unsigned int seed;
                float phase;
                float step;
                unsigned int i;

                CVEC_ZERO(p);
                seed = self->seed;
                phase = 0.0f;
                if (self->random == 1) {
                    phase += func_0031D108(&seed) * SWEEP_PI;
                }
                func_002B60D0(&np, &self->anim.base);
                cVec_set4(&rot, 0.0f, np.y, phase, 1.0f);
                step = SWEEP_TURN / self->num;
                for (i = 0; i < self->num; i++) {
                    MtxInitRotVec(mtx[0], &rot, 0);
                    mtx[3][1] = self->height * func_0031D108(&seed);
                    if (self->random == 1) {
                        rot.z += func_0031D108(&seed) * SWEEP_PI;
                    } else {
                        rot.z += step;
                    }
                    rot.z = Adjust_theta(rot.z);
                    ringOffset(&p, mtx, &dir);
                    CVEC_INIT_ADD_ASSIGN(np, p, &self->center);
                    cNode_setLocalTranslation(&self->anim.base, &np);
                    LinkObj_callLockOn((LinkObj *)self);
                }
                cVec_copy4(&np, &pos);
                cNode_setLocalTranslation(&self->anim.base, &np);
            }
        }
    } else {
        cVec pos = func_002B6310(&self->anim.base);
        cVec dir;
        cVec step;
        unsigned int i;

        CVEC_ZERO(dir);
        CVEC_ZERO(step);
        {
            CVEC_TEMPS;
            cVec tmp2;

            CVEC_SUB(&pos, &self->extent);
            cVec_copy3(&dir, &ret_);
            /* dir = pos - extent; step = (extent * 2.0f) / num */
            CVEC_INIT_MUL_S_BOUND(tmp_, tmp2, &self->extent, 2.0f);
            CVEC_INIT_DIV_S(ret_, tmp2, &tmp_, self->num);
            cVec_copy3(&step, &ret_);
        }
        for (i = 0; i < self->num; i++) {
            cVec np;

            CVEC_INIT_ADD_ASSIGN(np, dir, &step);
            cNode_setLocalTranslation(&self->anim.base, &np);
            LinkObj_callLockOn((LinkObj *)self);
        }
        {
            cVec np;

            cVec_copy4(&np, &pos);
            cNode_setLocalTranslation(&self->anim.base, &np);
        }
    }
}

}
