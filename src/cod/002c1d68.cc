/* sn-2.95.3-136 matched TU. */
/* C++: the four vectors are set from $vf0 by a loop that counts 3 down to -1 (0x2C1D6C, 0x2C1D94 to
 * 0x2C1DAC), what the compiler writes for an array of a class with a constructor (cVecCtor.h). In
 * C, with the array cleared by p[i] counted up, 8 words differ (of 193). */
#include "godhand/cVecCtor.h"

extern "C" {

#include "godhand/cArea.h"
#include "godhand/cGameObj.h"
#include "godhand/cModel.h"
#include "godhand/cSceAtManager.h"
#include "godhand/mtx.h"

#define DEG_TO_RAD  0.017453292f

/* out = e's area. When e has an object, the area is taken as relative to it, or to its part, and
 * moved into the world: with its whole matrix, or with its position only and no turn
 * (SCEAT_FLAG_NO_TURN) or the object's yaw plus e's own (SCEAT_FLAG_ANG_OFS). */
__attribute__((section(".text.func_002C1D68")))
void func_002C1D68(cSceAtManager *self, cArea *out, cSceAtUnit *e)
{
    cVecCtor p[4];
    float mtx[16];
    float base[16];
    int frame[3];
    float ang;

    *out = e->area;
    if (e->obj == 0)
        return;
    if (e->part < 0)
        MtxCopy(base, e->obj->mtx);
    else
        MtxCopy(base, cGameObj_childAt(e->obj, frame, e->part)->mtx);
    if (e->flags & SCEAT_FLAG_NO_TURN) {
        MtxInitRotY(mtx, 0.0f);
        mtx[12] = base[12];
        mtx[13] = base[13];
        mtx[14] = base[14];
    } else if (e->flags & SCEAT_FLAG_ANG_OFS) {
        /* (float): the doubled byte is converted before the multiply, as the int it is */
        ang = func_002C31D0(self, e->obj->rot.y + (float)(e->angOfs * 2) * DEG_TO_RAD);
        MtxInitRotY(mtx, ang);
        mtx[12] = base[12];
        mtx[13] = base[13];
        mtx[14] = base[14];
    } else {
        MtxCopy(mtx, base);
    }
    switch (out->type) {
    case CAREA_TYPE_QUAD:
        p[0].x = out->corner[0].x;
        p[0].y = out->y;
        p[0].z = out->corner[0].z;
        p[1].x = out->corner[1].x;
        p[1].y = out->y;
        p[1].z = out->corner[1].z;
        p[2].x = out->corner[2].x;
        p[2].y = out->y;
        p[2].z = out->corner[2].z;
        p[3].x = out->corner[3].x;
        p[3].y = out->y;
        p[3].z = out->corner[3].z;
        Tramp_func_0030A2B0_001508D8(&p[0], mtx, &p[0]);
        Tramp_func_0030A2B0_001508D8(&p[1], mtx, &p[1]);
        Tramp_func_0030A2B0_001508D8(&p[2], mtx, &p[2]);
        Tramp_func_0030A2B0_001508D8(&p[3], mtx, &p[3]);
        out->y = p[0].y;
        out->corner[0].x = p[0].x;
        out->corner[0].z = p[0].z;
        out->corner[1].x = p[1].x;
        out->corner[1].z = p[1].z;
        out->corner[2].x = p[2].x;
        out->corner[2].z = p[2].z;
        out->corner[3].x = p[3].x;
        out->corner[3].z = p[3].z;
        break;
    case CAREA_TYPE_CIRCLE:
        p[0].x = out->corner[0].x;
        p[0].y = out->y;
        p[0].z = out->corner[0].z;
        Tramp_func_0030A2B0_001508D8(&p[0], mtx, &p[0]);
        out->corner[0].x = p[0].x;
        out->y = p[0].y;
        out->corner[0].z = p[0].z;
        break;
    }
}

}
