/* sn-2.95.3-136 matched TU. */
#include "godhand/espSys.h"
#include "godhand/cVec.h"
#include "godhand/mtx.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"

/* Sets node up with func_00300E30, moves it to a random point of a circle around its translation
 * (the record's radius) and sends it off that way, with the record's own y, at speed * speedScale.
 * A direction of length 0 gives no velocity (0x30506C).
 * What matches, with the distance without it: the pointers dirp (7 words differ, of 114) and tmpp
 * (10), and the locals r (113 for 114 instructions), rec (115 for 114) and s (6 words differ). The
 * unit vector is cVec_unitOf written out: calling it, 11 words differ. dir is set field by field:
 * with cVec_set4, 6 words differ. */
__attribute__((section(".text.func_00304F80")))
void func_00304F80(espEmitter *self, EspAnim *node)
{
    float mtx[16];
    cVec dir;
    cVec ret;
    cVec center;
    cVec tmp;
    cVec unit;
    cVec *dirp;
    cVec *tmpp;
    float r;
    float s;
    float len;
    espSpawn *rec;

    func_00300E30(self, node);
    r = self->rec->radius;
    MtxInitRotY(mtx, fRand1_1() * 3.1415927f);

    dirp = &dir;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = r;
    dirp->w = 1.0f;
    sceVu0ApplyMatrix(dirp, mtx, dirp);

    func_002B6310(&center, &node->base);
    tmpp = &tmp;
    CVEC_COPY(tmp, dirp);
    CVEC_ADD_TO(tmp, &center);
    CVEC_COPY(ret, tmpp);
    cNode_setLocalTranslation(&node->base, &ret);

    dir.y = self->rec->dir[1];
    cVec_zero(&unit);
    len = Tramp_001F7DF8_00101E28(dirp);
    if (len > 0.0f) {
        float inv = 1.0f / len;

        cVec_set4(&unit, dir.x * inv, dir.y * inv, dir.z * inv, dir.w);
    }
    CVEC_COPY(tmp, &unit);

    rec = self->rec;
    s = rec->speed;
    CVEC_COPY(unit, tmpp);
    CVEC_MUL_SCALAR(unit, s);
    CVEC_COPY(center, &unit);
    s = rec->speedScale;
    CVEC_COPY(unit, &center);
    CVEC_MUL_SCALAR(unit, s);
    CVEC_COPY(ret, &unit);

    node->vel[0] = ret.x;
    node->vel[1] = ret.y;
    node->vel[2] = ret.z;
}
