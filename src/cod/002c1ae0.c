/* sn-2.95.3-136 matched TU. */
#include "godhand/angle.h"
#include "godhand/cGameObj.h"
#include "godhand/cOmBase.h"
#include "godhand/cSceAtManager.h"
#include "godhand/fpu.h"
#include "godhand/player.h"

/* Area hit check with a facing limit: build the unit's area, turn its heading by the attached
 * object's or part's yaw, test the area, then reject a hit where the player's yaw is outside the
 * allowed arc. */
__attribute__((section(".text.func_002C1AE0")))
int func_002C1AE0(cSceAtManager *self, cSceAtUnit *unit, float *areaA, float *areaB)
{
    cArea vol;
    int frame[3];
    cGameObj *pl;
    float ang;
    float yaw;
    float d;
    int hit;

    pl = Getplayer();
    ang = (float)(unit->ang * 2) * 0.017453292f;
    func_002C1D68(self, &vol, unit);
    if (unit->obj != 0) {
        if (unit->part < 0)
            yaw = unit->obj->rot.y;
        else
            yaw = cGameObj_childAt(unit->obj, frame, unit->part)->rot.y;
        if (!(unit->flags & 0x10))
            ang = func_002C31D0(self, ang + yaw);
        if (unit->flags & 0x20)
            ang = func_002C31D0(self, ang + (float)(unit->angOfs * 2) * 0.017453292f);
    }
    if (unit->param38)
        hit = cArea_HitCheck_1F83E8(&vol, areaA);
    else
        hit = cArea_HitCheck_1F83E8(&vol, areaB);
    if (hit == 1 && (unit->param38 & 2)) {
        FPU_ABS_S_TO(d, ang - pl->rot.y);
        if (3.1415927f < d)
            d = 6.2831855f - d;
        if ((float)(unit->arc * 2) * 0.017453292f < d)
            hit = 0;
    }
    return hit;
}
