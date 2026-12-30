/* cygnus-2.96 matched TU. */
#include "godhand/SfdLibWork.h"

/* cygnus-2.96 candidate: SFTIM_IsExecTime */

extern void SFTIM_GetTime(int a0, int *t0, int *t1);
extern void sftim_IsTakeOffExecTime(int a0, int a1, int a2, int *a3);
extern void sftim_IsGrExecTime(int a0, int *out, float cur, float t);

__attribute__((section(".text.SFTIM_IsExecTime")))
void SFTIM_IsExecTime(int a0, int a1, int a2, int *a3, int scale)
{
    int t[2];
    int *w = (int *)&D_003EE270; /* (int *): w is an int * here, for its raw offsets */
    int m;
    int nt;
    int mode;
    float vt;
    float vt2;
    SFTIM_GetTime(a0, &t[0], &t[1]);
    m = t[1];
    if (m == 1) {
        if (t[0] == -2) {
            *a3 = 1;
            return;
        }
        sftim_IsTakeOffExecTime(a0, a1, a2, a3);
        return;
    }
    vt = (float)a1 * 10000.0f / (float)a2;

    nt = t[0] + m * scale / w[2];
    mode = *(int *)(a0 + 0xA48);
    vt2 = (float)nt * 10000.0f / (float)m;
    t[0] = nt;
    if (mode != 1) {
        sftim_IsGrExecTime(a0, a3, vt, vt2);
        return;
    }
    if (vt <= vt2) {
        *a3 = 1;
    } else {
        *a3 = 0;
    }
}
