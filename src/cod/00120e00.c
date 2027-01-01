/* sn-2.95.3-136 matched TU. */


#include "godhand/cCollisionSolid.h"
#include "godhand/cEm00.h"
#include "godhand/pl00Fn.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cSnd.h"
#include "godhand/vu0.h"
#include "godhand/cCoreSave.h"
#include "godhand/cGameObj.h"
#include "godhand/pl00.h"
#include "godhand/cEmManage.h"
#include "godhand/gameWork.h"
#include "godhand/motion.h"
























__attribute__((section(".text.func_00120E00")))
void func_00120E00(void *a0)
{
    cGameObj *s0 = a0;
    cEm00 *s1;
    cVec buf __attribute__((aligned(16)));

    s0->hitFlash = 5.0f;
    s0->objFlags = s0->objFlags | 0x10000;
    /* (pl00 *): s0 is the player, held here as a cGameObj */
    s1 = ((pl00 *)s0)->unk694;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)s0, 0);
    cEmManage_SetPlCatched(&D_005864F0);
    switch (s0->step) {
    case 0: {
        float v;
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xCF, a0, 0, 0, 0, 0);
        if (s1 != 0)
            func_0012C0F8(s0, (int)(s1->unk76C * 30.0f));
        buf.y = 0.0f;
        v = buf.y;
        buf.x = -0.07f;
        buf.z = 1.0074f;
        buf.w = 1.0f;
        func_001299F0(s0, s1, &buf, 0, v);
        cEm00_GetPlMotion(s1, 0x28, v, v);
        CallWithAndClearField698_12AC28(s0);
        func_0012B928(s0);
        cCoreSave_addGameLevelPoint(&D_00569B70, -0x140);
        *(int *)((char *)s0 + 0x15B0) = 0x1E;
        *(short *)((char *)s0 + 0x56E) = 0xF;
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
        float v;
        buf.y = 0.0f;
        v = buf.y;
        buf.x = -0.07f;
        buf.z = 0.4842f;
        buf.w = 1.0f;
        func_001299F0(s0, s1, &buf, 1, v);
        cEm00_GetPlMotion(s1, 0x29, v, v);
        s0->step = s0->step + 1;
    }
    /* fallthrough */
    case 3:
        func_00124EC0(s0);
        moveMotion(s0);
        cObjBase_addNullSpeed_Rotation((cObjBase *)s0, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s0, 1.0f);
        if ((s0->seqFlags & 1) && *(int *)((char *)s0 + 0x15B4) != 0) {
            *(int *)((char *)s0 + 0x15B4) = 0;
            if (s1 != 0)
                func_0012C0F8(s0, (int)(s1->unk76C * 30.0f));
        } else {
            *(int *)((char *)s0 + 0x15B4) = 1;
        }
        break;
    case 4: {
        float v;
        buf.y = 0.0f;
        v = buf.y;
        buf.x = -0.066f;
        buf.z = 0.488f;
        buf.w = 1.0f;
        func_001299F0(s0, s1, &buf, 1, v);
        cEm00_GetPlMotion(s1, 0x2B, v, v);
        *(int *)((char *)s0 + 0x15B0) = 0x28;
        s0->step = s0->step + 1;
    }
    /* fallthrough */
    case 5:
        func_00124EC0(s0);
        if (*(int *)((char *)s0 + 0x15B0) != 0) {
            int t = *(int *)((char *)s0 + 0x15B0) - 1;
            *(int *)((char *)s0 + 0x15B0) = t;
            if (t <= 0) {
                s0->hp = 0;
                cSnd_DieDemoStart(&D_005FEE00);
                cCoreSave_addGameLevelPoint(&D_00569B70, -0x3E8);
                *(short *)((char *)s0 + 0x434) = s0->motionFlags | 8;
                func_0012C348(s0, 2);
                D_00747A24 |= 8;
            }
        }
        moveMotion(s0);
        cObjBase_addNullSpeed_Rotation((cObjBase *)s0, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s0, 1.0f);
        break;
    case 6: {
        float v;
        buf.y = 0.0f;
        v = buf.y;
        buf.x = -0.066f;
        buf.z = 0.488f;
        buf.w = 1.0f;
        func_001299F0(s0, s1, &buf, 1, v);
        cEm00_GetPlMotion(s1, 0x2A, v, v);
        s0->step = s0->step + 1;
    }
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
        if (func_00123938(s0, 1)) {
            pl00_clearMotionCam(s0, 0, 0);
            s0->mode = 0;
            s0->phase = 0;
            s0->step = 0;
            s0->stepArg = 0;
        }
        break;
    default:
        break;
    }
}
