/* sn-2.95.3-136 matched TU. */
/* C++: cVec's constructor and operator= build the part's position (0x270264 to 0x2702A0). */
extern "C" {
#include "godhand/cEm00.h"
#include "godhand/cModel.h"
#include "godhand/cOmBase.h"
}
#include "godhand/cVecCtor.h"

/* Per sway joint: the child index of its part, the gain of a push that is positive and of one
 * that is not, and the lowest and highest x of the part. */
extern int D_003BF8B8[8];
extern float D_003BF8D8[8];
extern float D_003BF8F8[8];
extern float D_003BF918[8];
extern float D_003BF938[8];

/* The push a times joint no's gain for its sign. The name is ours. */
static __inline__ float swayScale(float a, unsigned int no)
{
    /* A return in each branch: with one gain pointer picked by ?:, 19 words differ (of 117). */
    if (a > 0.0f) {
        return a * D_003BF8D8[no];
    }
    return a * D_003BF8F8[no];
}

/* Adds x to sway[no] and returns that element. The name is ours. */
static __inline__ float &swayAdd(float *sway, unsigned int no, float x)
{
    float &s = sway[no];

    s += x;
    return s;
}

/* Pushes sway joint no by a, plus the bias unk1940, and then by b, poses the joint's part at its
 * local position moved in x by the sway times speedRate, and clamps that x to the joint's range,
 * zeroing the sway when it leaves it. Does nothing for a joint above 7 or a missing part. */
__attribute__((section(".text.func_00270160")))
void func_00270160(cEm00 *self, unsigned int no, float a, float b)
{
    cVecCtor v;
    int frame[3];
    cParts *part;

    if (no >= 8) {
        return;
    }
    /* cast: cEm00 starts with its cOmBase. */
    part = cOmBase_childAtIdx((cOmBase *)self, frame, D_003BF8B8[no]);
    if (part == 0) {
        return;
    }
    part->partFlags |= CPARTS_NO_BLEND | CPARTS_NO_MOTION_POS;
    a += self->unk1940;
    float x = swayScale(a, no);
    swayAdd(self->sway, no, x);
    x = swayScale(b, no);
    float &cur = swayAdd(self->sway, no, x);

    v = cVecCtor(part->mtxLocal[12], part->mtxLocal[13], part->mtxLocal[14]);
    v.x += cur * self->speedRate;
    if (v.x < D_003BF918[no]) {
        v.x = D_003BF918[no];
        cur = 0.0f;
    }
    if (D_003BF938[no] < v.x) {
        v.x = D_003BF938[no];
        cur = 0.0f;
    }
    cVec_copy3(part->anchor, &v);
}
