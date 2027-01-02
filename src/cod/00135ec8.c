/* sn-2.95.3-136 matched TU. */
#include "godhand/lineGeom.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"




__attribute__((section(".text.func_00135EC8")))
int func_00135EC8(void *a0, void *a1, void *a2, void *a3, void *a4) {
    char buf[0x50] __attribute__((aligned(16)));
    char *s3 = (char *)a0;
    char *s2 = (char *)a4;
    char *p;
    float t;
    float d;

    VU0_SQC2_VF0(buf, 0x10);
    VU0_LQC2(4, a1, 0x0);
    VU0_LQC2(5, s3, 0x0);
    VU0_VSUB_XYZ(4, 4, 5);
    VU0_SQC2(4, buf, 0x10);
    p = buf + 0x10;
    VU0_LQC2(4, p, 0x0);
    VU0_SQC2(4, buf, 0x0);
    VU0_SQC2_VF0(buf, 0x10);

    sceVu0Normalize(p, a2);
    t = sceVu0InnerProduct(p, a3);
    t = t - sceVu0InnerProduct(p, s3);
    d = sceVu0InnerProduct(p, buf);

    if (d != 0.0f) {
        t = t / d;
        if (t >= 0.0f) {
            if (t <= 1.0f) {
                if (s2 != 0) {
                    char *q = buf + 0x40;
                    char *r;

                    VU0_LQC2(4, buf, 0x0);
                    VU0_SQC2(4, buf, 0x40);
                    VU0_LQC2(4, buf, 0x40);
                    VU0_LOAD_SCALAR(5, t);
                    VU0_VMULX_XYZ(4, 4, 5);
                    VU0_SQC2(4, buf, 0x40);
                    VU0_LQC2(4, q, 0x0);
                    VU0_SQC2(4, buf, 0x30);
                    r = buf + 0x30;

                    VU0_LQC2(4, s3, 0x0);
                    VU0_SQC2(4, buf, 0x40);
                    VU0_VADD_XYZ_IP(buf, 0x40, r);
                    VU0_LQC2(4, q, 0x0);
                    VU0_SQC2(4, buf, 0x20);

                    if (s2 != buf + 0x20) {
                        *(float *)(s2 + 0x0) = *(float *)(buf + 0x20);
                        *(float *)(s2 + 0x4) = *(float *)(buf + 0x24);
                        *(float *)(s2 + 0x8) = *(float *)(buf + 0x28);
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}
