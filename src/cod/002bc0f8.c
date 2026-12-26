/* sn-2.95.3-136 matched TU. */
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/lineGeom.h"
#include "godhand/fpu.h"
#include "godhand/cCollisionSolid.h"

/* Stepped capsule test. The capsule with the larger radius (b's on a tie) gives p0, p1, rA and
 * lenA, the other q0, q1 and rB. Returns 1 when p0, p1 or one of the steps points between them,
 * lenA / (steps + 1) apart, is within rA + rB of the segment q0-q1 (LengthPositionToGivenLine at
 * 0x2BC268, 0x2BC290, 0x2BC41C), else 0; steps is lenA / rA truncated, 0 when negative. */
__attribute__((section(".text.func_002BC0F8")))
int func_002BC0F8(void *a0, void *a1, float r0, float len0, void *b0, void *b1, float r1,
                  float len1)
{
    cVec p0;
    cVec p1;
    cVec q0;
    cVec q1;
    cVec dir;
    CVEC_TEMPS;
    float rA;
    float lenA;
    float rB;
    float step;
    unsigned int steps;
    unsigned int i;
    cVec *tp;

    CVEC_ZERO(p0);
    CVEC_ZERO(p1);
    CVEC_ZERO(q0);
    CVEC_ZERO(q1);
    if (r1 < r0) {
        CVEC_ASSIGN(p0, a0);
        /* One pass, as WEIGHT6 in 002f5020.cc: the loop depth on this reference puts rA in f21 and
         * lenA in f22, as retail does (div.s $f1, $f22, $f21 at 0x2BC2B0). Without it, rA and
         * lenA swap: 7 words differ (of 222). */
        do { rA = r0; } while (0);
        CVEC_ASSIGN(p1, a1);
        lenA = len0;
        CVEC_ASSIGN(q0, b0);
        CVEC_ASSIGN(q1, b1);
        rB = r1;
    } else {
        CVEC_ASSIGN(p0, b0);
        rA = r1;
        CVEC_ASSIGN(p1, b1);
        lenA = len1;
        CVEC_ASSIGN(q0, a0);
        CVEC_ASSIGN(q1, a1);
        rB = r0;
    }
    if (LengthPositionToGivenLine(&p0, &q0, &q1, 0) <= rB + rA) {
        return 1;
    }
    if (LengthPositionToGivenLine(&p1, &q0, &q1, 0) <= rB + rA) {
        return 1;
    }
    /* Retail converts in place (cvt.w.s $f1, $f1 at 0x2BC2CC); 0 when negative, else the (int)
     * cast, converts into $f0: 2 words differ (of 222). */
    steps = fpu_truncNonNeg(lenA / rA);
    step = lenA / (steps + 1);
    CVEC_ZERO(dir);
    /* Retail sets s3 to &tmp_ (0x2BC324) and loads through it (0x2BC33C, 0x2BC3C0): with &tmp_
     * in place of tp, 8 words differ (of 222). CVEC_SET_SUB and CVEC_FROM_RET for these lines:
     * 229 for 222 instructions. */
    tp = &tmp_;
    VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, &p1, &p0);
    VU0_LQC2(4, tp, 0);
    VU0_SQC2_MEM(4, &ret_, 0);
    dir.x = ret_.x;
    dir.y = ret_.y;
    dir.z = ret_.z;
    cVec_unitOf(&tmp_, &dir);
    VU0_LQC2(4, tp, 0);
    VU0_SQC2_MEM(4, &ret_, 0);
    dir.x = ret_.x;
    dir.y = ret_.y;
    dir.z = ret_.z;
    CVEC_MUL_SCALAR(dir, step);
    for (i = 0; i < steps; i++) {
        CVEC_ADD_TO(p0, &dir);
        if (LengthPositionToGivenLine(&p0, &q0, &q1, 0) <= rB + rA) {
            return 1;
        }
    }
    return 0;
}
