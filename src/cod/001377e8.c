/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"
#include "godhand/fpu.h"

/* Tests the segment start..end against the sphere at center. On a hit it returns 1 and,
 * when hit is given, stores the first point of contact there. */
__attribute__((section(".text.cCollisionSolid_segmentHitsSphere")))
int cCollisionSolid_segmentHitsSphere(cVec *start, cVec *end, cVec *center, float radius, cVec *hit)
{
    cVec toStart;
    cVec u;
    cVec dir;
    /* retail's temporary is at sp+0x30 and the return slot at sp+0x40; CVEC_TEMPS is 16 words */
    cVec tmp_;
    cVec ret_;
    float b;
    float c;
    float disc;
    float t;
    float root;

    /* retail zeros u, then subtracts (0x137824, 0x137830). Combined, 6 words differ. */
    VU0_SQC2_VF0_MEM(&u, 0);
    VU0_VSUB_XYZ_MEM(&u, 0, start, center);
    CVEC_COPY(toStart, &u);
    CVEC_INIT_SUB_AT(dir, end, start);
    cVec_unitOf(&tmp_, &dir);
    CVEC_COPY(u, &tmp_);
    b = sceVu0InnerProduct(&toStart, &u);
    c = sceVu0InnerProduct(&toStart, &toStart) - radius * radius;
    if (c > 0.0f && b > 0.0f) {
        return 0;
    }
    disc = b * b - c;
    if (disc < 0.0f) {
        return 0;
    }
    /* bare sqrt.s at 0x13793C; __builtin_sqrtf is 157 for 150 */
    FPU_SQRT_S(root, disc);
    t = -b - root;
    if (cVec_distSq(end, start) < t * t) {
        return 0;
    }
    if (t < 0.0f) {
        t = 0.0f;
    }
    if (hit != 0) {
        /* retail keeps &ret_ in $v0 from 0x1379A8; without s_, 151 for 150 */
        cVec *s_ = &ret_;

        /* scale in ret_, add in ret_ (0x1379C0, 0x1379E0). CVEC_INIT_MUL_S then ADD: 152 for 150 */
        VU0_LQC2(4, &u, 0);
        VU0_SQC2_MEM(4, &ret_, 0);
        VU0_VSCALE_XYZ_MEM(&ret_, 0, t);
        VU0_LQC2(4, s_, 0);
        VU0_SQC2_MEM(4, &tmp_, 0);
        VU0_LQC2(4, start, 0);
        VU0_SQC2_MEM(4, &ret_, 0);
        VU0_VADD_XYZ_IP(&ret_, 0, &tmp_);
        VU0_LQC2(4, s_, 0);
        VU0_SQC2_MEM(4, &dir, 0);
        cVec_copy3(hit, &dir);
    }
    return 1;
}
