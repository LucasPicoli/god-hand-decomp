/* sn-2.95.3-136 matched TU. */

#include "godhand/cCollisionSolid.h"
#include "godhand/lineGeom.h"
#include "godhand/objField.h"

/* sn-2.95.3-136 matched TU. */
#include "godhand/vu0.h"
#include "godhand/sceVu0.h"






__attribute__((section(".text.func_002BCD58")))
int func_002BCD58(void *mtx, float k, float h, cVec *pt)
{
    cVec buf[5];
    float *c;
    float *b;
    float *d;
    float len;

    VU0_SQC2_VF0(buf, 0x0);
    VU0_SQC2_VF0(buf, 0x10);
    c = &buf[2].x;
    b = &buf[1].x;
    VU0_SQC2_VF0(buf, 0x20);
    ForwardVec3At30_147C60(buf, mtx);
    d = &buf[4].x;
    buf[1].y = h;
    VU0_LQC2(4, b, 0x0);
    VU0_SQC2(4, c, 0x20);
    sceVu0ApplyMatrix(d, mtx, d);
    VU0_LQC2(4, d, 0x0);
    VU0_SQC2(4, buf, 0x30);
    {
        float x = buf[3].x;
        float y = buf[3].y;
        float z = buf[3].z;

        buf[1].x = x;
        buf[1].y = y;
        buf[1].z = z;
    }
    VU0_SQC2_VF0(buf, 0x40);
    VU0_LQC2(4, b, 0x0);
    VU0_LQC2(5, buf, 0x0);
    VU0_VSUB_XYZ(4, 4, 5);
    VU0_SQC2(4, c, 0x20);
    VU0_LQC2(4, d, 0x0);
    VU0_SQC2(4, buf, 0x30);
    {
        float x = buf[3].x;
        float y = buf[3].y;
        float z = buf[3].z;

        buf[2].x = x;
        buf[2].y = y;
        buf[2].z = z;
    }
    VU0_SQC2_VF0(buf, 0x40);
    len = Tramp_001F7DF8_00101E28(c);
    if (len > 0.0f) {
        float inv = 1.0f / len;

        buf[4].x = buf[2].x * inv;
        buf[4].y = c[1] * inv;
        buf[4].z = c[2] * inv;
        buf[4].w = c[3];
    }
    VU0_LQC2(4, d, 0x0);
    VU0_SQC2(4, buf, 0x30);
    {
        float x = buf[3].x;
        float y = buf[3].y;
        float z = buf[3].z;

        buf[2].x = x;
        buf[2].y = y;
        buf[2].z = z;
    }
    VU0_LQC2(4, buf, 0x20);
    VU0_LOAD_SCALAR(5, k);
    VU0_VMULX_XYZ(4, 4, 5);
    VU0_SQC2(4, buf, 0x20);
    VU0_VADD_XYZ_IP(buf, 0x0, c);
    VU0_LQC2(4, buf, 0x10);
    VU0_LQC2(5, c, 0x0);
    VU0_VSUB_XYZ(4, 4, 5);
    VU0_SQC2(4, buf, 0x10);
    return LengthPositionToGivenLine(pt, buf, (cVec *)b, 0) <= k;
}

#include "godhand/vu0.h"






__attribute__((section(".text.func_002BB488")))
int func_002BB488(cVec *pt, float r, void *mtx, float a3, float a4) {
    cVec buf[5];
    cVec *p1;
    cVec *p2;
    cVec *p3;
    float len;
    float dist;

    VU0_SQC2_VF0(buf, 0x0);
    VU0_SQC2_VF0(buf, 0x10);
    p1 = &buf[2];
    p3 = &buf[1];
    VU0_SQC2_VF0(buf, 0x20);
    ForwardVec3At30_147C60(buf, mtx);
    p2 = &buf[4];
    buf[1].y = a4;
    VU0_LQC2(4, p3, 0x0);
    VU0_SQC2(4, p1, 0x20);
    sceVu0ApplyMatrix(p2, mtx, p2);
    VU0_LQC2(4, p2, 0x0);
    VU0_SQC2(4, buf, 0x30);
    {
        float x = buf[3].x;
        float y = buf[3].y;
        float z = buf[3].z;

        buf[1].x = x;
        buf[1].y = y;
        buf[1].z = z;
    }
    VU0_SQC2_VF0(buf, 0x40);
    VU0_LQC2(4, p3, 0x0);
    VU0_LQC2(5, buf, 0x0);
    VU0_VSUB_XYZ(4, 4, 5);
    VU0_SQC2(4, p1, 0x20);
    VU0_LQC2(4, p2, 0x0);
    VU0_SQC2(4, buf, 0x30);
    {
        float x = buf[3].x;
        float y = buf[3].y;
        float z = buf[3].z;

        buf[2].x = x;
        buf[2].y = y;
        buf[2].z = z;
    }
    VU0_SQC2_VF0(buf, 0x40);
    len = Tramp_001F7DF8_00101E28(p1);
    if (len > 0.0f) {
        float inv = 1.0f / len;

        buf[4].x = buf[2].x * inv;
        buf[4].y = p1->y * inv;
        buf[4].z = p1->z * inv;
        buf[4].w = p1->w;
    }
    VU0_LQC2(4, p2, 0x0);
    VU0_SQC2(4, buf, 0x30);
    {
        float x = buf[3].x;
        float y = buf[3].y;
        float z = buf[3].z;

        buf[2].x = x;
        buf[2].y = y;
        buf[2].z = z;
    }
    VU0_LQC2(4, buf, 0x20);
    VU0_LOAD_SCALAR(5, a3);
    VU0_VMULX_XYZ(4, 4, 5);
    VU0_SQC2(4, buf, 0x20);
    VU0_VADD_XYZ_IP(buf, 0x0, p1);
    VU0_LQC2(4, buf, 0x10);
    VU0_LQC2(5, p1, 0x0);
    VU0_VSUB_XYZ(4, 4, 5);
    VU0_SQC2(4, buf, 0x10);
    dist = LengthPositionToGivenLine(pt, buf, p3, 0);
    return dist <= r + a3;
}
