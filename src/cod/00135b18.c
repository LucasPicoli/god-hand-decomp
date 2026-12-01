/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/vu0.h"

typedef struct TriFrame {
    cVec near;                  /* 0x00 */
    cVec centroid;              /* 0x10 */
    cVec sum;                   /* 0x20 */
    cVec ret;                   /* 0x30 */
    cVec tmp;                   /* 0x40 */
} TriFrame;

/* Argument order sets the c.lt.s operand order (maxf(db, da) at 0x00135C48). */
static __inline__ float maxf(float a, float b)
{
    return a < b ? b : a;
}

/* Whether the sphere at center touches the triangle a b c. Returns 0 at once
 * when center's squared distance to the centroid exceeds the largest squared
 * corner distance plus radius squared; otherwise tests the closest point of the
 * triangle (func_00135348), which goes to hit (if given) on a hit. */
__attribute__((section(".text.SphereTriangle")))
int SphereTriangle(cVec *center, float radius, cVec *a, cVec *b, cVec *c, cVec *hit)
{
    TriFrame f __attribute__((aligned(16))); /* sqc2 writes f; no byte effect */
    cVec *tmp;
    float da;
    float db;
    float dc;
    float m;
    float rr;

    VU0_SQC2_VF0_MEM(&f.near, 0);
    /* Binding tmp after zeroing near keeps retail's addiu order (bound where it
     * is declared: 4 words differ; &f.tmp at each use: 7). */
    tmp = &f.tmp;
    VU0_LQC2_SQC2_MEM(4, &f.tmp, a);
    VU0_VADD_XYZ_IP(&f.tmp, 0, b);
    VU0_LQC2_SQC2_MEM(4, &f.ret, tmp);

    VU0_LQC2_SQC2_MEM(4, &f.tmp, &f.ret);
    VU0_VADD_XYZ_IP(&f.tmp, 0, c);
    VU0_LQC2_SQC2_MEM(4, &f.sum, tmp);

    VU0_LQC2_SQC2_MEM(4, &f.tmp, &f.sum);
    VU0_VSCALE_XYZ_MEM(&f.tmp, 0, 0.333333343f);
    VU0_LQC2_SQC2_MEM(4, &f.centroid, tmp);

    da = cVec_distSq(&f.centroid, a);
    db = cVec_distSq(&f.centroid, b);
    dc = cVec_distSq(&f.centroid, c);
    m = maxf(db, da);
    m = maxf(m, dc);
    rr = radius * radius;
    if (m + rr < cVec_distSq(center, &f.centroid)) {
        return 0;
    }
    func_00135348(&f.near, center, a, b, c);
    if (cVec_distSq(center, &f.near) <= rr) {
        if (hit != 0) {
            cVec_copy3(hit, &f.near);
        }
        return 1;
    }
    return 0;
}
