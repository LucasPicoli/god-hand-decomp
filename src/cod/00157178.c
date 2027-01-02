/* sn-2.95.3-136 matched TU. */


/* sn-2.95.3-136 candidate. */

__attribute__((section(".text.GetPointCalcPointLine")))
void GetPointCalcPointLine(float *p, float *q, float *r, float *out) {
    float dx = q[0] - p[0];
    float dy = q[1] - p[1];
    float dz = q[2] - p[2];
    float ex = r[0] - p[0];
    float ey = r[1] - p[1];
    float ez = r[2] - p[2];
    float t = (dx * ex + dy * ey + dz * ez) / (dx * dx + dy * dy + dz * dz);

    out[0] = p[0] + t * dx;
    out[1] = p[1] + t * dy;
    out[2] = p[2] + t * dz;
    out[3] = 1.0f;
}

#include "godhand/vu0.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cCamManager.h"
#include "godhand/espSys.h"





__attribute__((section(".text.func_002F6F48")))
void func_002F6F48(char *p) {
    cVec eye;
    cVec pos;
    float hi;
    float lim;
    float save;
    float scale;
    float d;
    float *src;
    float b;

    hi = *(float *)(p + 0x2B8);
    lim = hi - *(float *)(p + 0x2BC);
    save = *(float *)(p + 0x194);

    VU0_SQC2_VF0_MEM(&eye, 0);
    src = &D_005CAFF0[0]->eye.x;
    if (&eye.x != src) {
        eye.x = src[0];
        eye.y = src[1];
        eye.z = src[2];
    }
    pos = StoreVecFromFieldB0_2B6160(p);

    scale = 1.0f;
    d = eye.x;
    b = pos.x;
    d = d - b;
    d = __builtin_fabsf(d);
    if (lim < d) {
        if (d < hi) {
            scale = 1.0f - (d - lim) / *(float *)(p + 0x2BC);
        } else {
            scale = 0.0f;
        }
    }
    d = eye.z;
    b = pos.z;
    d = d - b;
    d = __builtin_fabsf(d);
    if (lim < d) {
        if (d < hi) {
            scale = scale * (1.0f - (d - lim) / *(float *)(p + 0x2BC));
        } else {
            scale = 0.0f;
        }
    }
    *(float *)(p + 0x194) = *(float *)(p + 0x194) * scale;
    /* (LinkObj *): this file reads the node through an untyped pointer. */
    LinkObj_callLockOn((LinkObj *)p);
    *(float *)(p + 0x194) = save;
}
