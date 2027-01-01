/* sn-2.95.3-136 matched TU. */


#include "godhand/cCollisionSolid.h"
#include "godhand/cEm00.h"
#include "godhand/pl00.h"
#include "godhand/pl00Fn.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cSnd.h"
#include "godhand/vu0.h"
#include "godhand/cCoreSave.h"
#include "godhand/cGameObj.h"
#include "godhand/cEmManage.h"
#include "godhand/motion.h"
#include "godhand/gameWork.h"






















__attribute__((section(".text.func_0011C608")))
void func_0011C608(void *a0)
{
    cGameObj *s0 = a0;
    cEm00 *s1;
    cVec v __attribute__((aligned(16)));

    s0->objFlags |= 0x10000;
    s0->hitFlash = 5.0f;
    /* (pl00 *): s0 is the player, held here as a cGameObj */
    s1 = ((pl00 *)s0)->unk694;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)s0, 0);
    cEmManage_SetPlCatched(&D_005864F0);
    switch (s0->step) {
    case 0: {
        float z;
        v.y = 0.0f;
        z = v.y;
        v.x = -0.0746000037f;
        v.z = 0.637199998f;
        v.w = 1.0f;
        func_001299F0(s0, s1, &v, 0, z);
        CallWithAndClearField698_12AC28(s0);
        func_0012B928(s0);
        cEm00_GetPlMotion(s1, 7, z, z);
        *(short *)((char *)s0 + 0x56E) = 0xF;
        cCoreSave_addGameLevelPoint(&D_00569B70, -0x140);
        s0->step = s0->step + 1;
    }
    /* fallthrough */
    case 1:
        if (*(short *)((char *)s0 + 0x56E) != 0 && s1 != 0) {
            cVec *q = &s1->vel;
            cVec *p;
            *(short *)((char *)s0 + 0x56E) = *(unsigned short *)((char *)s0 + 0x56E) - 1;
            p = s0->pos;
            VU0_VADD_XYZ_IP(p, 0, q);
        }
        func_00124EC0(s0);
        if (moveMotion(s0))
            s0->step = s0->step + 1;
        cObjBase_addNullSpeed_Rotation((cObjBase *)s0, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s0, 1.0f);
        break;
    case 2: {
        float z;
        v.y = 0.0f;
        z = v.y;
        v.x = -0.0746000037f;
        v.z = 0.637199998f;
        v.w = 1.0f;
        func_001299F0(s0, s1, &v, 0, z);
        cEm00_GetPlMotion(s1, 8, z, z);
        *(int *)((char *)s0 + 0x15B0) = 5;
        s0->step = s0->step + 1;
    }
    /* fallthrough */
    case 3:
        func_00124EC0(s0);
        if (moveMotion(s0))
            *(int *)((char *)s0 + 0x15B0) = 5;
        if (*(int *)((char *)s0 + 0x15B0) != 0) {
            int t = *(int *)((char *)s0 + 0x15B0) - 1;
            *(int *)((char *)s0 + 0x15B0) = t;
            if (t == 0) {
                if (s1 != 0)
                    func_0012C0F8(s0, (int)(s1->unk76C * 10.0f));
                func_0012C348(s0, 0);
            }
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)s0, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s0, 1.0f);
        break;
    case 4:
        cEm00_GetPlMotion(s1, 9, 3.0f, 0.0f);
        *(int *)((char *)s0 + 0x15B0) = 0x1E;
        cSnd_DieDemoStart(&D_005FEE00);
        cCoreSave_addGameLevelPoint(&D_00569B70, -0x3E8);
        s0->step = s0->step + 1;
    /* fallthrough */
    case 5:
        func_00124EC0(s0);
        *(short *)((char *)s0 + 0x434) = s0->motionFlags | 8;
        if (moveMotion(s0))
            D_00747A24 |= 8;
        cObjBase_addNullSpeed_Rotation((cObjBase *)s0, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s0, 1.0f);
        break;
    case 6:
        cEm00_GetPlMotion(s1, 0xA, 3.0f, 0.0f);
        s0->step = s0->step + 1;
    /* fallthrough */
    case 7:
        func_00124EC0(s0);
        if (moveMotion(s0)) {
            pl00_clearMotionCam(s0, 0, 0);
            s0->mode = 0;
            s0->phase = 0;
            s0->step = 0;
            s0->stepArg = 0;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)s0, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s0, 1.0f);
        break;
    default:
        break;
    }
}
