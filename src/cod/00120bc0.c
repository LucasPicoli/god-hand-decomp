/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cSnd.h"
#include "godhand/cGameObj.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/pl00.h"
#include "godhand/pl00Fn.h"
#include "godhand/cEm00.h"
#include "godhand/cEmManage.h"
#include "godhand/motion.h"
#include "godhand/gameWork.h"

__attribute__((section(".text.func_00120BC0")))
void func_00120BC0(void *a0)
{
    cGameObj *s1 = a0;
    cEm00 *s0;
    cVec buf;
    s1->hitFlash = 5.0f;
    /* (pl00 *): s1 is the player, held here as a cGameObj */
    s0 = ((pl00 *)s1)->unk694;
    s1->objFlags = s1->objFlags | 0x10000;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)s1, 0);
    cEmManage_SetPlCatched(&D_005864F0);
    switch (s1->step) {
    case 0:
    {
        float z;
        CallWithAndClearField698_12AC28(s1);
        func_0012B928(s1);
        if (s0 != 0)
            func_0012C0F8(s1, (int)(s0->unk76C * 30.0f));
        cCoreSave_addGameLevelPoint(&D_00569B70, -0x140);
        buf.y = 0.0f;
        buf.x = 0.0273f;
        buf.z = 1.369f;
        buf.w = 1.0f;
        z = buf.y;
        func_001299F0(s1, s0, &buf, 0, z);
        cEm00_GetPlMotion(s0, 0x22, z, z);
        if (s1->hp <= 0) {
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xD6, a0, 0, 0, 0, 0);
            func_0012C348(s1, 2);
        } else {
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xD7, a0, 0, 0, 0, 0);
            func_0012C348(s1, 2);
        }
        *(int *)((char *)s1 + 0x15B0) = 1;
        *(short *)((char *)s1 + 0x56E) = 0xF;
        (s1->step)++;
    }
    case 1:
        func_00124EC0(s1);
        if (moveMotion(s1) != 0) {
            if (s1->hp <= 0) {
                D_00747A24 |= 8;
            } else {
                pl00_clearMotionCam(s1, 0, 0);
                *(char *)((char *)s1 + 0x2F4) = 1;
                *(char *)((char *)s1 + 0x2F5) = 4;
                *(char *)((char *)s1 + 0x2F6) = 0;
                *(char *)((char *)s1 + 0x2F7) = 0;
            }
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)s1, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s1, 1.0f);
        break;
    }
}
