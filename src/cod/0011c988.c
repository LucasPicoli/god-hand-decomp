/* sn-2.95.3-136 matched TU. */


/* sn-2.95.3-136 matched TU. */






















#include "godhand/cCollisionSolid.h"
#include "godhand/cEm00.h"
#include "godhand/pl00.h"
#include "godhand/pl00Fn.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/vu0.h"
#include "godhand/cCoreSave.h"
#include "godhand/cGameObj.h"
#include "godhand/cEmManage.h"
#include "godhand/motion.h"
#include "godhand/player.h"
#include "godhand/cHeatSys.h"

__attribute__((section(".text.func_0011C988")))
void func_0011C988(void *a0)
{
    cGameObj *s1 = a0;
    cEm00 *s2;
    cVec v __attribute__((aligned(16)));

    s1->hitFlash = 5.0f;
    s1->objFlags |= 0x10000;
    /* (pl00 *): s1 is the player, held here as a cGameObj */
    s2 = ((pl00 *)s1)->unk694;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)s1, 0);
    cEmManage_SetPlCatched(&D_005864F0);
    switch (s1->step) {
    case 0: {
        float z;
        CallWithAndClearField698_12AC28(s1);
        func_0012B928(s1);
        v.y = 0.0f;
        z = v.y;
        v.x = -0.0822f;
        v.z = 0.0009f;
        v.w = 1.0f;
        func_001299F0(s1, s2, &v, 0, z);
        cEm00_GetPlMotion(s2, 0xB, z, z);
        switch (cCoreSave_getGameLevel(&D_00569B70)) {
        default:
        case 1:
            *(float *)((char *)s1 + 0x15C0) = 0.1f;
        case 2:
            *(float *)((char *)s1 + 0x15C0) = 0.2f;
        case 3:
            *(float *)((char *)s1 + 0x15C0) = 0.5f;
        case 4:
            *(float *)((char *)s1 + 0x15C0) = 0.5f;
        case 5:
            *(float *)((char *)s1 + 0x15C0) = 1.0f;
        }
        cCoreSave_addGameLevelPoint(&D_00569B70, -0x140);
        *(int *)((char *)s1 + 0x15B0) = 0xA;
        *(short *)((char *)s1 + 0x56E) = 0xF;
        s1->step = s1->step + 1;
    }
    /* fallthrough */
    case 1: {
        cVec *q = &s2->vel;
        cVec *p = s1->pos;
        VU0_VADD_XYZ_IP(p, 0, q);
        func_00124EC0(s1);
        if (moveMotion(s1))
            s1->step = s1->step + 1;
        cObjBase_addNullSpeed_Rotation((cObjBase *)s1, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s1, 1.0f);
        break;
    }
    case 2: {
        float z;
        v.y = 0.0f;
        z = v.y;
        v.x = -0.0822f;
        v.z = 0.0009f;
        v.w = 1.0f;
        func_001299F0(s1, s2, &v, 0, z);
        cEm00_GetPlMotion(s2, 0xC, z, z);
        switch (cCoreSave_getGameLevel(&D_00569B70)) {
        default:
        case 1:
            *(float *)((char *)s1 + 0x15C0) = 0.1f;
        case 2:
            *(float *)((char *)s1 + 0x15C0) = 0.2f;
        case 3:
            *(float *)((char *)s1 + 0x15C0) = 0.5f;
        case 4:
            *(float *)((char *)s1 + 0x15C0) = 0.5f;
        case 5:
            *(float *)((char *)s1 + 0x15C0) = 1.0f;
        }
        *(int *)((char *)s1 + 0x15B0) = 0xA;
        *(short *)((char *)s1 + 0x56E) = 0xF;
        s1->step = s1->step + 1;
    }
    /* fallthrough */
    case 3:
        if (*(short *)((char *)s1 + 0x56E) != 0 && s2 != 0) {
            cVec *p;
            cVec *q;
            *(short *)((char *)s1 + 0x56E) = *(unsigned short *)((char *)s1 + 0x56E) - 1;
            p = s1->pos;
             
            q = &s2->vel;
            VU0_VADD_XYZ_IP(p, 0, q);
        }
        func_00124EC0(s1);
        moveMotion(s1);
        cHeatSys_SubHeatGage(&D_005CB000, 0, *(float *)((char *)s1 + 0x15C0));
        if (*(int *)((char *)s1 + 0x15B0) != 0) {
            *(int *)((char *)s1 + 0x15B0) = *(int *)((char *)s1 + 0x15B0) - 1;
        } else {
            *(int *)((char *)s1 + 0x15B0) = 0xA;
            if (s2 != 0) {
                float t = s2->unk76C;
                func_0012C0F8(s1, (int)(t + t));
            }
            if (s1->hp <= 0)
                s1->hp = 1;
        }
        func_0012C348(s1, 4);
        cObjBase_addNullSpeed_Rotation((cObjBase *)s1, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s1, 1.0f);
        break;
    case 4: {
        float z;
        v.y = 0.0f;
        z = v.y;
        v.x = 0.1133f;
        v.z = 0.7251f;
        v.w = 1.0f;
        func_001299F0(s1, s2, &v, 1, z);
        cEm00_GetPlMotion(s2, 0xD, 3.0f, z);
        s1->step = s1->step + 1;
    }
    /* fallthrough */
    case 5:
        func_00124EC0(s1);
        *(short *)((char *)s1 + 0x434) = s1->motionFlags | 8;
        if (moveMotion(s1)) {
            pl00_clearMotionCam(s1, 0, 0);
            s1->mode = 0;
            s1->phase = 0;
            s1->step = 0;
            s1->stepArg = 0;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)s1, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s1, 1.0f);
        break;
    case 6: {
        float z;
        v.y = 0.0f;
        z = v.y;
        v.x = -0.1007f;
        v.z = 0.3456f;
        v.w = 1.0f;
        func_001299F0(s1, s2, &v, 1, z);
        cEm00_GetPlMotion(s2, 0xE, 3.0f, z);
        s1->step = s1->step + 1;
    }
    /* fallthrough */
    case 7:
        func_00124EC0(s1);
        if (moveMotion(s1)) {
            pl00_clearMotionCam(s1, 0, 0);
            s1->mode = 0;
            s1->phase = 0;
            s1->step = 0;
            s1->stepArg = 0;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)s1, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s1, 1.0f);
        break;
    default:
        break;
    }
}
