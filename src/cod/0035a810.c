/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"
#include "godhand/SfdLibWork.h"

/* cygnus-2.96 candidate: sftim_GetVtimeTmr */

__attribute__((section(".text.sftim_GetVtimeTmr")))
void sftim_GetVtimeTmr(void *a0, int a1, int *a2, int *a3)
{
    int *dp = (int *)&D_003EE270; /* (int *): dp is an int * here, for its raw offsets */
    int t;
    if (GetArrayElemA0C_35A1C8(a0, 0x47) == 1) {
        t = *(volatile int *)(a1 + 0x2D0);
        *a2 = *(volatile int *)(a1 + 0x2A8) - t;
        *a3 = dp[2];
    } else {
        *a2 = *(volatile int *)(a1 + 0x2DC) - *(volatile int *)(a1 + 0x2D0);
        *a3 = *(volatile int *)(a1 + 0x2E0);
    }
}
