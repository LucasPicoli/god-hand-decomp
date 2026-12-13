/* sn-2.95.3-136 matched TU. */
#include "godhand/espSys.h"
#include "godhand/cOmBase.h"
#include "godhand/vecInline.h"
#include "godhand/cVec.h"

/* *dst = half the vector from the partner part rec->part names to the partner part
 * self->part names, from the translation row of each part's world matrix; returns dst. */
__attribute__((section(".text.LinkObj_halfSpan")))
cVec *LinkObj_halfSpan(cVec *dst, LinkObj *self)
{
    cVec half;
    cVec from;
    int frame[3];
    cVec to;
    cOmBase *p;

    CVEC_COPY(half, &D_00747B00);
    p = cOmBase_childAtIdx(self->partner, frame, self->rec->part);
    vec4_set_point(&from.x, p->mtx[12], p->mtx[13], p->mtx[14]);
    p = cOmBase_childAtIdx(self->partner, frame, self->part);
    vec4_set_point(&to.x, p->mtx[12], p->mtx[13], p->mtx[14]);
    half.x = (to.x - from.x) * 0.5f;
    half.y = (to.y - from.y) * 0.5f;
    half.z = (to.z - from.z) * 0.5f;
    CVEC_STORE(dst, half);
    return dst;
}
