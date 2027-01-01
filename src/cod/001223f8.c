/* sn-2.95.3-136 matched TU. */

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

__attribute__((section(".text.func_001223F8")))
void func_001223F8(void *a0)
{
    cGameObj *s1 = a0;
    cEm00 *s0;
    cVec buf;

    s1->hitFlash = 5.0f;
    /* (pl00 *): s1 is the player, held here as a cGameObj */
    s0 = ((pl00 *)s1)->unk694;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)s1, 0);
    cEmManage_SetPlCatched(&D_005864F0);
    s1->objFlags = s1->objFlags | 0x10000;
    switch (s1->step) {
    case 0:
    {
        float z;

        buf.y = 0.0f;
        buf.x = -0.284f;
        buf.z = 0.587f;
        buf.w = 1.0f;
        z = buf.y;
        func_001299F0(s1, s0, &buf, 0, z);
        CallWithAndClearField698_12AC28(s1);
        func_0012B928(s1);
        cEm00_GetPlMotion(s0, 0x34, z, z);
        *(short *)((char *)s1 + 0x56E) = 0xF;
        cCoreSave_addGameLevelPoint(&D_00569B70, -0x140);
        (s1->step)++;
    }
        /* fallthrough */
    case 1:
        if (*(short *)((char *)s1 + 0x56E) != 0 && s0 != 0) {
            cVec *p;
            cVec *q;

            *(short *)((char *)s1 + 0x56E) = *(unsigned short *)((char *)s1 + 0x56E) - 1;
            p = s1->pos;
            q = &s0->vel;
            VU0_VADD_XYZ_IP(p, 0, q);
        }
        func_00124EC0(s1);
        if (moveMotion(s1) != 0) {
            (s1->step)++;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)s1, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s1, 1.0f);
        break;
    case 2:
    {
        float z;

        buf.y = 0.0f;
        buf.x = -0.17f;
        buf.z = 0.414f;
        buf.w = 1.0f;
        z = buf.y;
        func_001299F0(s1, s0, &buf, 1, z);
        cEm00_GetPlMotion(s0, 0x35, z, z);
        *(int *)((char *)s1 + 0x15B0) = 5;
        (s1->step)++;
    }
        /* fallthrough */
    case 3:
        func_00124EC0(s1);
        if (moveMotion(s1) != 0) {
            *(int *)((char *)s1 + 0x15B0) = 5;
        }
        if ((s1->seqFlags & 1) != 0) {
            if (*(int *)((char *)s1 + 0x15B0) != 0) {
                *(int *)((char *)s1 + 0x15B0) = 0;
                if (s0 != 0) {
                    func_0012C0F8(s1, (int)(s0->unk76C * 30.0f));
                }
                func_0012C348(s1, 0);
            }
        } else {
            *(int *)((char *)s1 + 0x15B0) = 1;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)s1, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s1, 1.0f);
        break;
    case 4:
    {
        float z;

        buf.y = 0.0f;
        buf.x = -0.18f;
        buf.z = 0.4f;
        buf.w = 1.0f;
        z = buf.y;
        func_001299F0(s1, s0, &buf, 1, z);
        cEm00_GetPlMotion(s0, 0x36, 3.0f, z);
        *(int *)((char *)s1 + 0x15B0) = 0x1E;
        if (s1->hp <= 0) {
            s1->hp = 0;
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xD6, a0, 0, 0, 0, 0);
            cSnd_DieDemoStart(&D_005FEE00);
            cCoreSave_addGameLevelPoint(&D_00569B70, -0x3E8);
            *(short *)((char *)s1 + 0x434) = s1->motionFlags | 8;
        } else {
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xD7, a0, 0, 0, 0, 0);
        }
        (s1->step)++;
    }
        /* fallthrough */
    case 5:
        func_00124EC0(s1);
        *(short *)((char *)s1 + 0x434) = s1->motionFlags | 8;
        if (moveMotion(s1) != 0) {
            if (s1->hp > 0) {
                pl00_clearMotionCam(s1, 0, 0);
                *(char *)((char *)s1 + 0x2F4) = 1;
                *(char *)((char *)s1 + 0x2F5) = 4;
                *(char *)((char *)s1 + 0x2F6) = 0;
                *(char *)((char *)s1 + 0x2F7) = 0;
            } else {
                D_00747A24 |= 8;
            }
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)s1, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s1, 1.0f);
        break;
    case 6:
    {
        float z;

        buf.y = 0.0f;
        buf.x = -0.17f;
        buf.z = 0.414f;
        buf.w = 1.0f;
        z = buf.y;
        func_001299F0(s1, s0, &buf, 1, z);
        cEm00_GetPlMotion(s0, 0x37, 3.0f, z);
        *(int *)((char *)s1 + 0x15B0) = 0x1E;
        (s1->step)++;
    }
        /* fallthrough */
    case 7:
        func_00124EC0(s1);
        *(short *)((char *)s1 + 0x434) = s1->motionFlags | 8;
        if (moveMotion(s1) != 0) {
            pl00_clearMotionCam(s1, 0, 0);
            *(char *)((char *)s1 + 0x2F4) = 0;
            *(char *)((char *)s1 + 0x2F5) = 0;
            *(char *)((char *)s1 + 0x2F6) = 0;
            *(char *)((char *)s1 + 0x2F7) = 0;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)s1, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s1, 1.0f);
        break;
    default:
        break;
    }
}
