/* sn-2.95.3-136 matched TU. */

#include "godhand/cSceAtManager.h"
#include "godhand/vu0.h"
#include "godhand/gameWork.h"
#include "godhand/player.h"

__attribute__((section(".text.func_002C1CC8")))
int func_002C1CC8(cSceAtManager *self, cSceAtUnit *unit) {
    cVec v[2];
    cGameObj *obj;
    cVec *src;
    char *p;
    int i;

    obj = Getplayer();

    p = (char *)v;
    for (i = 1; i != -1; i--) {
        VU0_SQC2_VF0(p, 0x0);
        p += 0x10;
    }

    if ((D_00747A78 & 0x2000000) != 0) {
        return 0;
    }

    src = obj->pos;
    if (&v[0] != src) {
        v[0].x = src->x;
        v[0].y = src->y;
        v[0].z = src->z;
    }
    v[0].y = v[0].y + 1.0f;
    return 1;
}
