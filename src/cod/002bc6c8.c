/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136 candidate. */
#include "godhand/vu0.h"

#include "godhand/objField.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/sceVu0.h"

static __inline__ void CopyVec3(float *d, float *s)
{
    if (d != s) {
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
    }
}

__attribute__((section(".text.func_002BC6C8")))
int func_002BC6C8(void *obj, float f12, float f13, void *mtx, cVec *src)
{
    cVec f[5];
    float v[8][4];
    float *pB;
    float *pC;
    float *pD;
    float *d;
    float *pT;
    char *s;
    char *z;
    float len;
    float t;
    unsigned int i;
    int n;

    VU0_SQC2_VF0(f, 0x0);
    VU0_SQC2_VF0(f, 0x10);
    pC = &f[2].x;
    pB = &f[1].x;
    VU0_SQC2_VF0(f, 0x20);
    ForwardVec3At30_147C60(f, obj);
    pD = &f[4].x;
    f[1].y = f13;
    VU0_LQC2(4, pB, 0x0);
    VU0_SQC2(4, pC, 0x20);
    sceVu0ApplyMatrix(pD, obj, pD);
    VU0_LQC2(4, pD, 0x0);
    VU0_SQC2(4, f, 0x30);
    f[1].x = f[3].x;
    f[1].y = f[3].y;
    f[1].z = f[3].z;
    VU0_SQC2_VF0(f, 0x40);
    VU0_LQC2(4, pB, 0x0);
    VU0_LQC2(5, f, 0x0);
    VU0_VSUB_XYZ(4, 4, 5);
    VU0_SQC2(4, pC, 0x20);
    VU0_LQC2(4, pD, 0x0);
    VU0_SQC2(4, f, 0x30);
    f[2].x = f[3].x;
    f[2].y = f[3].y;
    f[2].z = f[3].z;
    VU0_SQC2_VF0(f, 0x40);
    len = Tramp_001F7DF8_00101E28(pC);
    if (0.0f < len) {
        t = 1.0f / len;
        f[4].w = pC[3];
        f[4].x = f[2].x * t;
        f[4].y = pC[1] * t;
        f[4].z = pC[2] * t;
    }
    VU0_LQC2(4, pD, 0x0);
    VU0_SQC2(4, f, 0x30);
    f[2].x = f[3].x;
    f[2].y = f[3].y;
    f[2].z = f[3].z;
    VU0_LQC2(4, f, 0x20);
    VU0_LOAD_SCALAR(5, f12);
    VU0_VMULX_XYZ(4, 4, 5);
    VU0_SQC2(4, f, 0x20);
    VU0_VADD_XYZ_IP(f, 0x0, &f[2]);
    VU0_LQC2(4, f, 0x10);
    VU0_LQC2(5, &f[2], 0x0);
    VU0_VSUB_XYZ(4, 4, 5);
    VU0_SQC2(4, f, 0x10);
    f13 = f13 - (f12 + f12);
    z = (char *)v;
    n = 7;
    do {
        VU0_SQC2_VF0(z, 0x0);
        z += 0x10;
    } while (--n != -1);
    /* Only to match: without this do/while the registers of mtx and v are swapped, and 6 words
     * differ (of 160). */
    do {
        for (i = 0; i < 8; i++) {
            pT = &f[3].x;
            VU0_LQC2(4, &src[i], 0x0);
            VU0_SQC2(4, f, 0x30);
            sceVu0ApplyMatrix(pT, mtx, pT);
            VU0_LQC2(4, pT, 0x0);
            VU0_SQC2(4, f, 0x20);
            CopyVec3(v[i], &f[2].x);
        }
        /* (cVec *): the points at f and &f[1] and the eight in v are 16-byte rows */
        return func_002BC950(f, &f[1], f12, f13, (cVec *)v);
    } while (0);
}
