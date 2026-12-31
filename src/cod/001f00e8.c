/* sn-2.95.3-136 matched TU. */
#include "godhand/ColiseumBattle.h"
#include "godhand/cGameObj.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/capVu0.h"

/* Runs a line test from (0, 1, 0) 15 units towards a point 1 above obj. When it hits within
 * radius + 0.1 of that point, measured without y, and obj's hitFlash is not above zero,
 * func_001EFED0 gets the hit point and the vector from the point above obj back to (0, 1, 0). The
 * line's end and hit point also serve as temporaries of the vector arithmetic: retail has eight
 * vector slots, 0x30($sp) to 0xA0($sp). */
__attribute__((section(".text.func_001F00E8")))
void func_001F00E8(ColiseumBattle *self, cGameObj *obj, float radius)
{
    cVec from;
    cVec target;
    cVec dir;
    cVec end;
    cVec hit;
    cVec diff;
    cVec push;
    cVec tmp_; /* the temporary CVEC_INIT_SUB builds in */

    cVec_set4(&from, 0.0f, 0.0f, 0.0f, 1.0f);
    CVEC_COPY(target, cGameObj_vLockOn(obj));
    target.y += 1.0f;
    from.y += 1.0f;
    /* dir = target - from, built in end. Retail forms &end, &target and &dir before the zero
     * store (0x1F0160 to 0x1F0170). With CVEC_INIT_SUB_AT(dir, &target, &from) and end as tmp_,
     * 14 words differ (of 157). */
    {
        cVec *t_ = &end;
        cVec *a_ = &target;
        cVec *r_ = &dir;

        VU0_SQC2_VF0_MEM(&end, 0);
        VU0_VSUB_XYZ_MEM(&end, 0, a_, &from);
        VU0_LQC2(4, t_, 0);
        VU0_SQC2_MEM(4, r_, 0);
    }
    cVec_unitOf(&hit, &dir);
    CVEC_COPY(end, &hit);
    cVec_copy3(&dir, &end);
    CVEC_MUL_SCALAR(dir, 15.0f);
    CVEC_COPY(hit, &from);
    CVEC_ADD_TO(hit, &dir);
    CVEC_COPY(end, &hit);
    cVec_zero(&hit);
    if (ChkLine(&from, &end, &hit, 0, 1, 0x24, 0, 0, 0, 0, 0, 0, 1) != 0) {
        float lim;
        float len;

        /* diff = hit - target, built in push. Retail forms &diff before the subtraction
         * (0x1F0298). With CVEC_INIT_SUB_AT(diff, &hit, &target) and push as tmp_, 7 words differ
         * (of 157). */
        {
            cVec *t_ = &push;
            cVec *r_ = &diff;

            VU0_ZERO_VSUB_XYZ_MEM(&push, 0, &hit, &target);
            VU0_LQC2(4, t_, 0);
            VU0_SQC2_MEM(4, r_, 0);
        }
        diff.y = 0.0f;
        len = capVu0LengthSq(&diff);
        lim = radius + 0.1f;
        if (len <= lim * lim) {
            CVEC_INIT_SUB(push, &from, &target);
            if (!(obj->hitFlash > 0.0f)) {
                func_001EFED0(self, &hit, &push);
            }
        }
    }
}
