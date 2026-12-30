/* sn-2.95.3-136 matched TU. */
#include "godhand/capVu0.h"
#include "godhand/cloth.h"
#include "godhand/fpu.h"
#include "godhand/vu0.h"

/* Push every free node within range of center along wind, less the farther it is. */
__attribute__((section(".text.Cloth_AddWind")))
void Cloth_AddWind(Cloth *self, cVec *center, cVec *wind, float range, float power)
{
    float rangeSq = range * range;
    int row;
    int col;
    cVec tmp;
    cVec d;
    cVec r;

    for (row = 0; row <= self->lastRow; row++) {
        for (col = 0; col <= self->lastCol; col++) {
            ClothNode *n = &self->node[(self->lastCol + 1) * row + col];

            if (n->unk48 == 0) {
                float lenSq;

                CVEC_ZERO(d);
                VU0_VSUB_XYZ_MEM(&d, 0, &n->pos, center);
                VU0_LQC2_SQC2_MEM(4, &tmp, &d);
                lenSq = capVu0LengthSq(&tmp);
                if (lenSq < rangeSq) {
                    float len;
                    float c;

                    FPU_SQRT_S(len, lenSq);
                    VU0_LQC2_SQC2_MEM(4, &r, wind);
                    VU0_VSCALE_XYZ_MEM(&r, 0, power);
                    VU0_LQC2_SQC2_MEM(4, &d, &r);
                    c = capVu0Cos(len / range);
                    VU0_LQC2_SQC2_MEM(4, &r, &d);
                    VU0_VSCALE_XYZ_MEM(&r, 0, c);
                    VU0_LQC2_SQC2_MEM(4, &tmp, &r);
                    VU0_VADD_XYZ_IP_TO(&n->push, 0, &tmp);
                }
            }
        }
    }
}
