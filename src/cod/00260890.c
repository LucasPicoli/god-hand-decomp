/* sn-2.95.3-136 matched TU. */

#include "godhand/vu0.h"
#include "godhand/cEm00.h"
#include "godhand/cEmManage.h"

static inline void cpy3(float *d, float *s)
{
    if (d != s) {
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
    }
}

__attribute__((section(".text.func_00260890")))
void func_00260890(cEm00 *self, int kind)
{
    float pos[4];
    SET_EM_DATA ep;
    SET_EM_DATA *e;
    float tmp;
    int h;

    if ((self->emNo ^ 0x21F) != 0) {
        return;
    }

    VU0_SQC2_VF0(pos, 0);
    cpy3(pos, &self->pos->x);

    e = &ep;
    tmp = self->rot.y;
    VU0_SQC2_VF0(pos, 0x20);
    h = self->actorId;
    e->entryNo = 0xFF;
    ep.objId = h;
    cpy3(&ep.pos.x, pos);
    ep.rot = tmp;
    ep.flags = 0x040C0000;
    ep.seBank = self->emNo;
    ep.entryNo = 0xFF;
    ep.seNo = 0;
    switch (kind) {
    default:
    case 0:
        ep.appPattern = 0x12;
        break;
    case 1:
        ep.appPattern = 0x13;
        break;
    case 2:
        ep.appPattern = 0x14;
        break;
    case 3:
        ep.appPattern = 0x15;
        break;
    case 4:
        ep.appPattern = 0x16;
        break;
    }
    cEmManage_EntryEm(&D_005864F0, &ep, 0, self);
}
