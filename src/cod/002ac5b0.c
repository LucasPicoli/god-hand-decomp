/* sn-2.95.3-136 matched TU. */
#include "godhand/CurveKey.h"

extern float ESLib_ESHermite(float a, float b, float c, float d, float e);

/* sn-2.95.3-136 matched TU. */

__attribute__((section(".text.func_002AC5B0")))
float func_002AC5B0(int a0, short t, int idx, void *tbl)
{
    HermiteKey *p;
    HermiteKey *q;

    p = (HermiteKey *)tbl + idx;
    q = p + 1;
    return ESLib_ESHermite((float)(t - p->time) / (float)(q->time - p->time),
                           0.0f, 1.0f,
                           p->tanOut * (1.0f / 4096.0f),
                           q->tanIn * (1.0f / 4096.0f));
}
