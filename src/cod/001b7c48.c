/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"

/* The launch velocity from start to end along a parabola that peaks height above the higher of
 * the two, under gravity; when height <= 0, end - start. */
__attribute__((section(".text.cOmBase_calcParabolaVector")))
void cOmBase_calcParabolaVector(cOmBase *self, cVec *out, const cVec *start, const cVec *end,
                                float height, float gravity)
{
    CVEC_TEMPS;
    cVec t;
    float peak;
    float totalT;
    float tDown;

    if (height <= 0.0f) {
        CVEC_SET_SUB(*out, end, start);
        return;
    }
    if (end->y < start->y) {
        peak = height + start->y;
    } else {
        peak = height + end->y;
    }
    FPU_SQRT_S(totalT, (peak - start->y) * -2.0f / gravity);
    FPU_SQRT_S(tDown, (peak - end->y) * -2.0f / gravity);
    totalT += tDown;
    CVEC_SET_SUB(*out, end, start);
    /* *out * 1.0f / totalT, as an operator* and an operator/ (our guess). Retail does multiply
     * by 1.0 at run time (0x1B7D40, 0x1B7D60) and divides after copying (0x1B7D74, 0x1B7D80). */
    CVEC_INIT_MUL_S_BOUND(tmp_, t, out, 1.0f);
    CVEC_COPY(t, &tmp_);
    CVEC_MUL_SCALAR(t, 1.0f / totalT);
    CVEC_COPY(ret_, &t);
    CVEC_FROM_RET(*out);
    FPU_SQRT_S(out->y, gravity * -2.0f * (peak - start->y));
}
