/* sn-2.95.3-136 matched TU. */
#include "godhand/pl00.h"
#include "godhand/cOmBase.h"
#include "godhand/cOmThrow.h"
#include "godhand/capVu0.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

/* The held object's position, through its getLockOnPos method. */
#define HELD_POS(self) \
    /* getLockOnPos takes the object, offset by its delta (as 0010f720.c:51) */ \
    cGameObj_vt((self)->held)->getLockOnPos( \
        (char *)(self)->held + cGameObj_vt((self)->held)->getLockOnPosDelta)

/* The player throws sub6A0, from 1.6 above the player. When it holds an object whose
 * actor id is outside 0x200-0x2FF, it aims 1.0 above that object's position; inside
 * that range, 0.5 above the object's first part, or 1.6 above its position when it has
 * no part; the direction is scaled to 0.7. Holding nothing, it throws along its own
 * matrix at (0, 0.01, 0.7). Then puts sub6A0 at the start point and clears it. Does
 * nothing when sub6A0 is 0. */
__attribute__((section(".text.func_0012B618")))
void func_0012B618(pl00 *self)
{
    cVec dir;
    cVec from;
    cVec *p;

    if (self->sub6A0 == 0) {
        return;
    }
    VU0_SQC2_VF0_MEM(&dir, 0);
    VU0_SQC2_VF0_MEM(&from, 0);
    CVEC_ASSIGN(from, self->base.pos);
    from.y += 1.6f;
    if (self->held != 0) {
        cVec aim;

        VU0_SQC2_VF0_MEM(&aim, 0);
        if (!(cGameObj_idInRange(self->held, 0x200, 0x300) & 0xFF)) {
            p = HELD_POS(self);
            aim.x = p->x;
            aim.y = p->y;
            aim.z = p->z;
            aim.y += 1.0f;
        } else {
            /* cGameObj_childAt (cGameObj.h:201) written out: retail stores the part count to
             * frame[0] (0x12B6E4) and never reads it. The helper itself gives 31 words differ
             * (of 195); frame[1] in place of frame[4] gives 193 for 195 instructions. */
            int frame[4];
            cGameObj *held;
            cOmBase *body;
            int cnt;

            held = self->held;
            if ((frame[0] = cnt = held->partNum) != 0)
                body = held->children[0];
            else
                body = 0;
            if (body != 0) {
                CVEC_ASSIGN(aim, body->pos);
                aim.y += 0.5f;
            } else {
                p = HELD_POS(self);
                aim.x = p->x;
                aim.y = p->y;
                aim.z = p->z;
                aim.y += 1.6f;
            }
        }
        /* dir = aim - from, then dir = unit(dir), then dir *= 0.7: each result
         * goes through its return slot. Without t, 7 words differ; without r, 8;
         * without u, 193 for 195 instructions.
         * Without the first self-check 194 for 195, without the second 191. */
        {
            cVec ret;
            cVec diff;
            cVec tmp;
            cVec *t = &tmp;
            cVec *r = &diff;
            cVec *u;

            VU0_ZERO_VSUB_XYZ_TO(&tmp, 0, &aim, &from);
            VU0_LQC2(4, t, 0);
            VU0_SQC2_MEM(4, &diff, 0);
            if (&dir != r) {
                dir.x = diff.x;
                dir.y = diff.y;
                dir.z = diff.z;
            }
            u = &ret;
            cVec_unitOf(&diff, &dir);
            VU0_LQC2(4, r, 0);
            VU0_SQC2_MEM(4, &ret, 0);
            if (&dir != u) {
                dir.x = ret.x;
                dir.y = ret.y;
                dir.z = ret.z;
            }
            VU0_VSCALE_XYZ_MEM(&dir, 0, 0.7f);
        }
    } else {
        dir.x = 0.0f;
        dir.y = 0.01f;
        dir.z = 0.7f;
        capVu0ApplyMatrixXYZ(&dir, self->base.mtx, &dir);
    }
    cOmThrow_SetThrow(self->sub6A0, &dir);
    CVEC_PUT(self->sub6A0->base.pos, from);
    CVEC_PUT(&self->sub6A0->base.posA, from);
    self->sub6A0 = 0;
}
