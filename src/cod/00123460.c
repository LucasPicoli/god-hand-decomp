/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/globals.h"
#include "godhand/cObjBase.h"
#include "godhand/cGameObj.h"
#include "godhand/motion.h"
#include "godhand/effectPos.h"
#include "godhand/gameWork.h"
#include "godhand/player.h"

/* sn-2.95.3-136 matched TU. */

extern int cHeatSys_SubHeatGage(void *a0, int a1, float f12);
extern int cHeatSys_GetHeatLv(void *a0);
extern void cOmWeapon_kickOff(int a0);

__attribute__((section(".text.func_00123460")))
void func_00123460(void *arg)
{
    cGameObj *s0 = arg;
    float g;
    int ph;

    g = D_003BD4A0;
    if (*(int *)((char *)s0 + 0x6A8) != 0) {
        if ((*(int *)((char *)s0 + 0x15F4) & 0x20) == 0) {
            cOmWeapon_kickOff(*(int *)((char *)s0 + 0x6A8));
            *(int *)((char *)s0 + 0x6A8) = 0;
            cCoreSave_clearPaper(&D_00569B70);
        }
    }
    ph = s0->mode;
    if (ph == 5) {
        return;
    }
    if (ph == 6) {
        return;
    }

    if (D_00747A2C.unk00 & 0x80000) {
        cHeatSys_SetHeatGage(&D_005CB000, *(float *)&D_005CB000);
        if (cCoreSave_getGodItemNum(&D_00569B70) < 3) {
            cCoreSave_addGodItem(&D_00569B70, 1);
        }
    }

    {
        int f1 = *(int *)((char *)s0 + 0x15F4);
        int msk = f1 & 0x200;
        int ok = (msk == 0);
        unsigned char *h = (unsigned char *)&D_005CB000;
        if (h[0x10] != 0) {
            if (ok) {
                if (f1 & 0x80000) {
                    g = g * 0.25f;
                }
                cHeatSys_SubHeatGage(h, 1, g * s0->speedRate);
            }
        }
    }

    if (*(int *)((char *)s0 + 0x15F4) & 0x20) {
        int lv;
        lv = cHeatSys_GetHeatLv(&D_005CB000);
        if (lv == 0) {
            int sta = *(unsigned short *)((char *)s0 + 0x5F2);
            if (sta != 0) {
                KillEffect(s0, 3, 2);
                *(unsigned short *)((char *)s0 + 0x5F2) = 0;
            }
        } else {
            int stb = *(unsigned short *)((char *)s0 + 0x5F2);
            if (stb != 1) {
            KillEffect(s0, 3, 2);
            *(unsigned short *)((char *)s0 + 0x5F2) = 1;
            switch (cCoreSave_getCostumeNo(&D_00569B70)) {
            case 0:
            case 2:
            case 4:
            case 6:
            default:
                /* (cObj *): cGameObj starts with cObj's fields */
                SetEffect(0, 0x25, (cObj *)Getplayer(), 0, 3, EFFECT_FOLLOW_OWNER);
                break;
            case 1:
            case 3:
            case 5:
            case 7:
                /* (cObj *): cGameObj starts with cObj's fields */
                SetEffect(0, 0x73, (cObj *)Getplayer(), 0, 3, EFFECT_FOLLOW_OWNER);
                break;
            }
            }
        }
    } else {
        int st2 = *(unsigned short *)((char *)s0 + 0x5F2);
        if (st2 != 3) {
            *(unsigned short *)((char *)s0 + 0x5F2) = 3;
            switch (cCoreSave_getCostumeNo(&D_00569B70)) {
            case 0:
            case 2:
            case 4:
            case 6:
            default:
                SetEffect(0, 0x21, arg, 0, 3, EFFECT_FOLLOW_OWNER);
                break;
            case 1:
            case 3:
            case 5:
            case 7:
                /* (cObj *): cGameObj starts with cObj's fields */
                SetEffect(0, 0x72, (cObj *)Getplayer(), 0, 3, EFFECT_FOLLOW_OWNER);
                break;
            }
        }
    }

    *(float *)((char *)s0 + 0x5DC) = 1.0f;
    s0->speedRate = 1.0f;
    SetMotionStep(s0, 1.0f);
}
