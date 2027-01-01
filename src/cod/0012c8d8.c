/* sn-2.95.3-136 matched TU. */


/* sn-2.95.3-136 matched TU. */







#include "godhand/vu0.h"
#include "godhand/cCoreSave.h"
#include "godhand/pl00.h"
#include "godhand/player.h"
#include "godhand/cOmWeapon.h"

__attribute__((section(".text.pl00_setPaper")))
void pl00_setPaper(pl00 *a0) {
    char *s0 = (char *)a0;
    cVec buf[2];
    cCoreSave *w;
    cGameObj *obj;

    if (*(int *)(s0 + 0x6A8) == 0) {
        w = &D_00569B70;
        cCoreSave_setPaper(w);
        obj = CreateObj(0x376, 0xFFFF);
        *(cGameObj **)(s0 + 0x6A8) = obj;
        if (obj != 0) {
            cGameObjVt *vt;
            float *src;
            float *src2;
            float *dst;
            float *d490;
            int *p100;

            vt = cGameObj_vt(obj);
            vt->initial((char *)obj + vt->initialDelta);

            dst = *(float **)(*(char **)(s0 + 0x6A8) + 0xF0);
            src = *(float **)(s0 + 0xF0);
            if (dst != src) {
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
            }
            src2 = *(float **)(s0 + 0xF0);
            d490 = (float *)(*(char **)(s0 + 0x6A8) + 0x490);
            if (d490 != src2) {
                d490[0] = src2[0];
                d490[1] = src2[1];
                d490[2] = src2[2];
            }
            p100 = (int *)(*(char **)(s0 + 0x6A8) + 0x100);
            p100[0] = 0;
            p100[1] = 0;
            p100[2] = 0;
            VU0_SQC2_VF0(buf, 0x0);
            VU0_SQC2_VF0(buf, 0x10);
            buf[0].x = 0.0f;
            buf[0].y = 0.047f;
            buf[0].z = -0.14f;
            switch (cCoreSave_getCostumeNo(w)) {
            case 0:
            case 1:
                break;
            case 2:
            case 3:
            case 4:
            case 5:
                buf[0].z = -0.155f;
                break;
            case 6:
            case 7:
                break;
            }
            buf[1].x = 0.0f;
            buf[1].y = 0.0f;
            buf[1].z = 0.0f;
            /* (cOmWeapon *): cOmWeapon_setParent takes the object in sub6A8 as a weapon */
            cOmWeapon_setParent((cOmWeapon *)a0->sub6A8, &a0->base, 2, &buf[0], &buf[1]);
        }
    }
}
