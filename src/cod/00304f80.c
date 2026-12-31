/* sn-2.95.3-136 matched TU. */
#include "godhand/espSys.h"
#include "godhand/cVec.h"
#include "godhand/mtx.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"

/* Sets node up with func_00300E30, moves it to a random point of a circle around its translation
 * (the record's emit.radius) and sends it off that way, with the record's own y, at speed
 * times emit.speedScale.
 * A direction of length 0 gives no velocity (0x30506C).
 * What matches, with the distance without it: the pointer tmpp (10 words differ, of 114), and the
 * locals r (113 for 114 instructions), rec (115 for 114) and s (6 words differ). */
__attribute__((section(".text.func_00304F80")))
void func_00304F80(espEmitter *self, EspAnim *node)
{
    float mtx[16];
    cVec dir;
    cVec ret;
    cVec center;
    cVec tmp;
    cVec unit;
    cVec *tmpp;
    float r;
    float s;
    espSpawn *rec;

    func_00300E30(self, node);
    r = self->rec->emit.radius;
    MtxInitRotY(mtx, fRand1_1() * 3.1415927f);

    cVec_set4(&dir, 0.0f, 0.0f, r, 1.0f);
    sceVu0ApplyMatrix(&dir, mtx, &dir);

    func_002B6310(&center, &node->base);
    tmpp = &tmp;
    CVEC_COPY(tmp, &dir);
    CVEC_ADD_TO(tmp, &center);
    CVEC_COPY(ret, tmpp);
    cNode_setLocalTranslation(&node->base, &ret);

    dir.y = self->rec->dir[1];
    cVec_unitOf(&unit, &dir);
    CVEC_COPY(tmp, &unit);

    rec = self->rec;
    s = rec->speed;
    CVEC_COPY(unit, tmpp);
    CVEC_MUL_SCALAR(unit, s);
    CVEC_COPY(center, &unit);
    s = rec->emit.speedScale;
    CVEC_COPY(unit, &center);
    CVEC_MUL_SCALAR(unit, s);
    CVEC_COPY(ret, &unit);

    node->vel[0] = ret.x;
    node->vel[1] = ret.y;
    node->vel[2] = ret.z;
}
