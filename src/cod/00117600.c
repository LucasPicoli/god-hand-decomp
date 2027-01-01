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



















__attribute__((section(".text.func_00117600")))
void func_00117600(void *a0)
{
    cGameObj *s1 = a0;
    cEm00 *s2;
    cVec buf __attribute__((aligned(16)));
    float v;
    float d0;
    float d1;

    s1->hitFlash = 5.0f;
    s1->objFlags = s1->objFlags | 0x10000;
    /* (pl00 *): s1 is the player, held here as a cGameObj */
    s2 = ((pl00 *)s1)->unk694;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)s1, 0);
    cEmManage_SetPlCatched(&D_005864F0);
    cEmManage_SetSlotWait(&D_005864F0, 2);
    *(int *)((char *)s1 + 0x15F4) = *(int *)((char *)s1 + 0x15F4) | 0x80000;

    switch (s1->step) {
    case 0:
        CallWithAndClearField698_12AC28(s1);
        func_0012B928(s1);
        d0 = 1.0f / s2->scale.x;
        d1 = 1.0f / s2->scale.z;
        buf.x = d0 * -0.5842f;
        buf.y = 0.0f;
        buf.z = d1 * 0.1376f;
        buf.w = 1.0f;
        v = buf.y;
        func_001299F0(s1, s2, &buf, 0, v);
        cEm00_GetPlMotion(s2, 0x38, v, v);
        cCoreSave_addGameLevelPoint(&D_00569B70, 0x64);
        if (s1->hp <= 0)
            s1->hp = 1;
        *(short *)((char *)s1 + 0x56E) = 0x1E;
        s1->step = s1->step + 1;
        /* fallthrough */
    case 1:
        func_00124EC0(s1);
        if (*(short *)((char *)s1 + 0x56E) != 0 && s2 != 0) {
            cVec *d;
            cVec *e = &s2->vel;
            *(short *)((char *)s1 + 0x56E) = *(unsigned short *)((char *)s1 + 0x56E) - 1;
            d = s1->pos;
            VU0_VADD_XYZ_IP(d, 0, e);
        }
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
    }
}
