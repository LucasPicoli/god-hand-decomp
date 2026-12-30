/* sn-2.95.3-136 matched TU. */
#include "godhand/cArea.h"
#include "godhand/cVec.h"

/* Is pt inside the area scaled about its centre. Matches retail. The corner locals and
 * lo/hi holding the floor and height first are our guess (each field is loaded once,
 * 0x1F85F0..0x1F85FC and 0x1F8644..0x1F8668). */
__attribute__((section(".text.func_001F85D0")))
int func_001F85D0(cArea *self, float *pt, float scale)
{
    cVec q[4];
    cVec c;
    cVec quarter;
    cVec sum3;
    cVec sum2;
    cVec sum1;
    cVec tmp_;
    float mid;
    float lo;
    float hi;
    float x0;
    float z0;
    float x1;
    float z1;
    float x2;
    float z2;
    float x3;
    float z3;

    CVEC_ZERO(q[0]);
    CVEC_ZERO(q[1]);
    CVEC_ZERO(q[2]);
    CVEC_ZERO(q[3]);
    CVEC_ZERO(c);
    lo = self->y;
    hi = self->height;
    mid = hi * 0.5f + lo;
    hi += lo;
    lo = (lo - mid) * scale + mid;
    hi = (hi - mid) * scale + mid;
    if (pt[1] < lo) {
        return 0;
    }
    if (hi < pt[1]) {
        return 0;
    }
    x0 = self->corner[0].x;
    z0 = self->corner[0].z;
    x1 = self->corner[1].x;
    z1 = self->corner[1].z;
    x2 = self->corner[2].x;
    z2 = self->corner[2].z;
    x3 = self->corner[3].x;
    z3 = self->corner[3].z;
    q[0].x = x0;
    q[0].y = 0.0f;
    q[0].z = z0;
    q[1].x = x1;
    q[1].y = 0.0f;
    q[1].z = z1;
    q[2].x = x2;
    q[2].y = 0.0f;
    q[2].z = z2;
    q[3].x = x3;
    q[3].y = 0.0f;
    q[3].z = z3;
    CVEC_INIT_ADD(sum1, &q[0], &q[1]);
    CVEC_INIT_ADD(sum2, &sum1, &q[2]);
    CVEC_INIT_ADD(sum3, &sum2, &q[3]);
    CVEC_INIT_MUL_S_LATE(quarter, &sum3, 0.25f);
    cVec_copy3(&c, &quarter);
    q[0].x = (x0 - c.x) * scale + c.x;
    q[0].y = 0.0f;
    q[0].z = (z0 - c.z) * scale + c.z;
    q[1].x = (x1 - c.x) * scale + c.x;
    q[1].y = 0.0f;
    q[1].z = (z1 - c.z) * scale + c.z;
    q[2].x = (x2 - c.x) * scale + c.x;
    q[2].y = 0.0f;
    q[2].z = (z2 - c.z) * scale + c.z;
    q[3].x = (x3 - c.x) * scale + c.x;
    q[3].y = 0.0f;
    q[3].z = (z3 - c.z) * scale + c.z;
    return func_001573C8(pt, &q[0], &q[1], &q[2], &q[3]) != 0;
}
