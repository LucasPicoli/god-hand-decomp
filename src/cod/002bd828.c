/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cVec.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"

/* No header declares MtxCopy yet: main has 48 local declarations of it in 5 shapes, 14 of
 * them this one (git grep -h "extern.*MtxCopy(" -- src). A header for it is its own change. */

/* Nonzero when two boxes overlap: each is centred half its height (size y)
 * above the origin of its matrix, copies the whole matrix (rows 0..2 into axis,
 * row 3 into pos) and takes half its size, and the pair goes to func_00136A88. */
__attribute__((section(".text.cCollisionSolid_boxesOverlap")))
int cCollisionSolid_boxesOverlap(void *mtxA, cVec *sizeA, void *mtxB, cVec *sizeB)
{
    cCollisionSolidBoxWorld boxA;
    cCollisionSolidBoxWorld boxB;
    cVec vC0;
    cVec vD0;
    cVec vE0;
    cVec vF0;
    float reach;
    /* Each pointer is bound where retail first computes it; the address at each
     * use instead gives the count_diff result shown. */
    cVec *pC0;                          /* 4 words differ */
    cVec *pE0;                          /* 12 words differ */
    cVec *pD0;                          /* 3 words differ */
    cVec *pF0;                          /* 16 words differ */

    CVEC_ZERO(boxA.center);
    CVEC_ZERO(boxA.size);
    CVEC_ZERO(boxB.center);
    CVEC_ZERO(boxB.size);

    pC0 = &vC0;
    pE0 = &vE0;
    vC0.y = sizeA->y * 0.5f;
    vC0.x = 0.0f;
    vC0.z = 0.0f;
    pC0->w = 1.0f;
    VU0_LQC2(4, pC0, 0);
    VU0_SQC2_MEM(4, &vE0, 0);
    sceVu0ApplyMatrix(pE0, mtxA, pE0);
    VU0_LQC2(4, pE0, 0);
    VU0_SQC2_MEM(4, &vD0, 0);
    pD0 = &vD0;
    /* Retail keeps the copy's self-check (beq at 0x2BD8C4); without it 116 for 119 instructions. */
    if (&boxA.center != pD0) {
        boxA.center.x = vD0.x;
        boxA.center.y = vD0.y;
        boxA.center.z = vD0.z;
    }

    MtxCopy(boxA.axis, mtxA);   /* 0x40 bytes: the copy runs on into boxA.pos */
    VU0_LQC2(4, sizeA, 0);
    VU0_SQC2_MEM(4, &vE0, 0);
    VU0_VSCALE_XYZ_MEM(&vE0, 0, 0.5f);
    VU0_LQC2(4, pE0, 0);
    VU0_SQC2_MEM(4, &vD0, 0);
    pF0 = &vF0;
    boxA.size.x = vD0.x;
    boxA.size.y = vD0.y;
    boxA.size.z = vD0.z;

    vD0.y = sizeB->y * 0.5f;
    vD0.x = 0.0f;
    vD0.z = 0.0f;
    pD0->w = 1.0f;
    VU0_LQC2(4, pD0, 0);
    VU0_SQC2_MEM(4, &vF0, 0);
    sceVu0ApplyMatrix(pF0, mtxB, pF0);
    VU0_LQC2(4, pF0, 0);
    VU0_SQC2_MEM(4, &vE0, 0);
    boxB.center.x = vE0.x;
    boxB.center.y = vE0.y;
    boxB.center.z = vE0.z;

    MtxCopy(boxB.axis, mtxB);
    VU0_LQC2(4, sizeB, 0);
    VU0_SQC2_MEM(4, &vF0, 0);
    VU0_VSCALE_XYZ_MEM(&vF0, 0, 0.5f);
    VU0_LQC2(4, pF0, 0);
    VU0_SQC2_MEM(4, &vE0, 0);
    boxB.size.x = vE0.x;
    boxB.size.y = vE0.y;
    boxB.size.z = vE0.z;

    return func_00136A88(&boxA, &boxB, &reach);
}
