/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

/* The point of box closest to p, into *out: start at the centre and walk along each axis by
 * p's offset on that axis (their inner product), clamped to the half size. */
__attribute__((section(".text.func_00137670")))
void func_00137670(const cVec *p, const cCollisionSolidBoxWorld *box, cVec *out)
{
    cVec d;
    int i;

    {
        cVec tmp_;

        CVEC_INIT_SUB_SPLIT(d, tmp_, (cVec *)p, (cVec *)&box->center);
    }
    cVec_copy3(out, &box->center);
    for (i = 0; i < 3; i++) {
        cVec ax;
        cVec step;
        float t;
        float h;

        cVec_set4(&ax, box->axis[i].x, box->axis[i].y, box->axis[i].z, 1.0f);
        t = sceVu0InnerProduct(&d, &ax);
        h = (&box->size.x)[i];
        if (h < t) {
            t = h;
        }
        h = -h;
        if (t < h) {
            t = h;
        }
        {
            cVec r;

            CVEC_INIT_MUL_S_BOUND(step, r, &ax, t);
        }
        VU0_VADD_XYZ_IP_TO(out, 0, &step);
    }
}
