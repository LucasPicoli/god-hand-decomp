/* sn-2.95.3-136 matched TU. */
#include "godhand/cIDBase.h"
#include "godhand/CurveKey.h"
#include "godhand/fpu.h"

/* The distance from a to b. The helper is our guess. FPU_SQRT_S: __builtin_sqrtf adds a compare and
 * a call to sqrtf, which retail doesn't have (sqrt.s at 0x2AC78C, 0x2AC904). */
static __inline__ float cIDPathPt_dist(cIDPathPt *a, cIDPathPt *b)
{
    float dx = __builtin_fabsf(a->x - b->x);
    float dy = __builtin_fabsf(a->y - b->y);
    float d;

    FPU_SQRT_S(d, dx * dx + dy * dy);
    return d;
}

/* The point of ent's path at t, along a Catmull-Rom curve. Walks the points from the second one on
 * until the length so far passes t of pathLen, then takes the curve between that point and the
 * next. 0, with *x and *y as they were, when t is over 1.0 or there are fewer than four points. */
__attribute__((section(".text.func_002AC6E0")))
int func_002AC6E0(cIDBaseObj *self, float t, float *x, float *y, cIDBaseEnt *ent)
{
    float len[32];
    cIDPathPt *pt;
    int i;
    int num;
    float want;
    float k;

    if (t > 1.0f) {
        return 0;
    }
    num = ent->src->pathNum;
    want = 0.0f;
    for (i = 1; i < num - 2; i++) {
        cIDPathPt *at = ent->part[0];

        want = t * ent->pathLen;
        /* At i = 1 this reads len[0], which nothing has set; retail does too (0x2AC790). */
        len[i] = cIDPathPt_dist(&at[i], &at[i + 1]) + len[i - 1];
        if (len[i] > want) {
            break;
        }
    }
    /* With if (num < 4) return 0 here, 1 word differs (of 101). */
    if (num >= 4) {
        k = (want - len[i - 1]) / (len[i] - len[i - 1]);
        pt = ent->part[0];
        *x = ESLib_ESCatMullRom(k, pt[i - 1].x, pt[i].x, pt[i + 1].x, pt[i + 2].x);
        *y = ESLib_ESCatMullRom(k, pt[i - 1].y, pt[i].y, pt[i + 1].y, pt[i + 2].y);
        return 1;
    }
    return 0;
}

/* func_002AC6E0 along straight lines. */
__attribute__((section(".text.func_002AC878")))
int func_002AC878(cIDBaseObj *self, float t, float *x, float *y, cIDBaseEnt *ent)
{
    float len[32];
    cIDPathPt *pt;
    int i;
    int num;
    float want;
    float k;

    if (t > 1.0f) {
        return 0;
    }
    num = ent->src->pathNum;
    want = 0.0f;
    for (i = 1; i < num - 2; i++) {
        cIDPathPt *at = ent->part[0];

        want = t * ent->pathLen;
        /* At i = 1 this reads len[0], which nothing has set; retail does too (0x2AC908). */
        len[i] = cIDPathPt_dist(&at[i], &at[i + 1]) + len[i - 1];
        if (len[i] > want) {
            break;
        }
    }
    if (num >= 4) {
        k = (want - len[i - 1]) / (len[i] - len[i - 1]);
        pt = ent->part[0];
        *x = pt[i].x + (pt[i + 1].x - pt[i].x) * k;
        *y = pt[i].y + (pt[i + 1].y - pt[i].y) * k;
        return 1;
    }
    return 0;
}
