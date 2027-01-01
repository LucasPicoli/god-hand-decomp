/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/sceVu0.h"

/* Whether two boxes overlap: transform each one's eight corners, then 1 when a
 * corner of either lies in the other. The two transform loops share i ($s3 at
 * 0x2BD51C and 0x2BD5A8); the tests use j and k ($s1 at 0x2BD600, $s0 at
 * 0x2BD638). One i for every loop: 26 words differ (of 124). j for both tests:
 * 6 words. The counters are unsigned: retail's tests are sltiu (0x2BD56C). As
 * int: 122 for 124 instructions. Each corner is copied with
 * VU0_LQC2_SQC2_MEM (0x2BD528). Split lqc2 then sqc2: 6 words. The copy back
 * is cVec_copy3 (the dest == &ret_ test at 0x2BD548). CVEC_FROM_RET: 126 for
 * 124. CVEC_SET_APPLY: 126 for 124. The corners are zeroed counting down from
 * 7 (0x2BD4B4). Counting up: 122 for 124. CVEC_TEMPS sits between a and b
 * (ret_ at 0x80, tmp_ at 0x90, b at 0xA0). After b: 14 words differ. */
__attribute__((section(".text.func_002BD4B0")))
int func_002BD4B0(void *mtxA, cVec *cornerA, void *mtxB, cVec *cornerB)
{
    cVec a[8];
    CVEC_TEMPS;
    cVec b[8];
    cVec *p;
    int n;
    unsigned int i;
    unsigned int j;
    unsigned int k;

    p = a;
    for (n = 7; n != -1; n--) {
        CVEC_ZERO(*p);
        p++;
    }
    for (i = 0; i < 8; i++) {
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
