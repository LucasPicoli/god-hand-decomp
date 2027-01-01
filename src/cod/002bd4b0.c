/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/sceVu0.h"

/* Whether two boxes overlap: transform each one's eight corners, then 1 when a
 * corner of either lies in the other, else 0. */
__attribute__((section(".text.cCollisionSolid_boxCornersOverlap")))
int cCollisionSolid_boxCornersOverlap(void *mtxA, cVec *cornerA, void *mtxB, cVec *cornerB)
{
    cVec a[8];
    CVEC_TEMPS;                         /* between a and b: sp+0x80 and sp+0x90, b at sp+0xA0 */
    cVec b[8];
    cVec *p;
    int n;
    /* unsigned: retail tests them with sltiu (0x2BD56C) */
    unsigned int i;                     /* both transform loops ($s3, 0x2BD51C and 0x2BD5A8) */
    unsigned int j;                     /* A's corners in B ($s1, 0x2BD600) */
    unsigned int k;                     /* B's corners in A ($s0, 0x2BD638) */

    /* counts down from 7, as retail does (0x2BD4B4) */
    p = a;
    for (n = 7; n != -1; n--) {
        CVEC_ZERO(*p);
        p++;
    }
    for (i = 0; i < 8; i++) {
        /* each copy is one load-and-store pair (0x2BD528); CVEC_SET_APPLY splits them */
        VU0_LQC2_SQC2_MEM(4, &tmp_, &cornerA[i]);
        sceVu0ApplyMatrix(&tmp_, mtxA, &tmp_);
        VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
        cVec_copy3(&a[i], &ret_);
    }
    p = b;
    for (n = 7; n != -1; n--) {
        CVEC_ZERO(*p);
        p++;
    }
    for (i = 0; i < 8; i++) {
        VU0_LQC2_SQC2_MEM(4, &tmp_, &cornerB[i]);
        sceVu0ApplyMatrix(&tmp_, mtxB, &tmp_);
        VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
        cVec_copy3(&b[i], &ret_);
    }
    for (j = 0; j < 8; j++) {
        if (func_002BB868(&a[j], 0.0f, b) == 1) {
            return 1;
        }
    }
    for (k = 0; k < 8; k++) {
        if (func_002BB868(&b[k], 0.0f, a) == 1) {
            return 1;
        }
    }
    return 0;
}
