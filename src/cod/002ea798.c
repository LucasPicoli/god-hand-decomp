/* sn-2.95.3-136 matched TU. */


#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/capVu0.h"
#include "godhand/cCamManager.h"
#include "godhand/cObjBaseFn.h"

/* sn-2.95.3-136 matched TU. */





__attribute__((section(".text.func_002EA798")))
float func_002EA798(void *arg) {
    char *s0 = (char *)arg;
    cVec pos;
    cVec eye;
    float r;

    pos = StoreVecFromFieldB0_2B6160(s0);
    CVEC_COPY(eye, &D_005CAFF0[0]->eye);
    if (*(float *)(s0 + 0x2C8) != 0.0f) {
        float k = 1000.0f;
        pos.x = pos.x - eye.x;
        pos.y = pos.y - eye.y;
        pos.z = pos.z - eye.z;
        VU0_LQC2(4, &pos, 0);
        VU0_LOAD_SCALAR(5, k);
        VU0_VMULX_XYZ(4, 4, 5);
        VU0_SQC2(4, &pos, 0);
        r = capVu0Length(&pos.x) / *(float *)(s0 + 0x2C8);
        if (1.0f < r) {
            r = 1.0f;
        }
        if (r < 0.0f) {
            r = 0.0f;
        }
        return 1.0f - r;
    }
    return 1.0f;
}
