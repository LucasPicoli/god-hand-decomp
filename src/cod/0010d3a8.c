/* sn-2.95.3-136 matched TU. */

#include "godhand/cCoreSave.h"
#include "godhand/cSnd.h"
#include "godhand/motion.h"
#include "godhand/pl00.h"
#include "godhand/cObjBase.h"
#include "godhand/cGameObj.h"

extern void InvokeVirtualAtField214AndForward_124E68(void *a0, float f);
extern int  moveMotion(void *a0);
extern void pl00_clearMotionCam(void *a0, int a1, int a2);
extern float capVu0MagnitudeXZ(void *a0, void *a1);
extern float capVu0MagnitudeSqXZ(void *a0, void *a1);
extern void cObjBase_addNullSpeed_Rotation(void *a0, float a1);
extern void cObjBase_addNullSpeed(void *a0, float a1);
extern void func_0010A438(void *a0);
extern void func_00124EC0(void *a0);
extern void InitRenderStruct_2A8608(void *a0, int a1, int a2, int a3, int a4, int a5);
extern void SetMotionStep(void *a0, float f12);
extern void cSnd_SeStop(void *a0, int a1);
extern void KillEffect(void *a0, int a1, int a2);
extern char *Getplayer(void);
extern int D_007474A0;
extern int D_003BC7D0[][5];
extern char D_005CB000[];
extern void cHeatSys_AddHeatGage(void *self, int force, float heat);

struct VtEnt { short delta; short index; void *pfn; };

#define F(o, T) (*(T *)((char *)s1 + (o)))
/* pl00 fields the header does not name yet (inside its unk5E8 pad and past 0x1590). */
#define MOVE        F(0x5E8, unsigned int)   /* the combo move being run */
#define PREV_MOVE F(0x5EC, int) /* the move before it, 0x72 when no combo slot was set */
#define COMBO_WINDOW                                                                               \
    F(0x5F0, short) /* frames left to chain the next hit; 0 clears the combo slot */
#define SLIDE_EXTRA F(0x1598, float)         /* extra forward slide of move 0x63, decays by 0.9 */
#define CHARGE_OUT  F(0x1610, float)         /* copy of stepScale read by the hit code */

/* The charged punch step of a combo: on entry it picks the next combo move and
 * its glow, then while the button is held it slows the motion, charges
 * stepScale and plays the charge sound; on release it fires the charged effect.
 * Every frame it slides the player forward and keeps the hit level set. */
__attribute__((section(".text.pl00_stepChargePunch")))
void pl00_stepChargePunch(void *a0)
{
    cGameObj *s1 = a0;
    pl00 *pl = a0;
    float v;

    if (s1->hp <= 0)
        s1->hp = 1;
    if (func_0010B2E8(s1, 0) != 0 && MOVE == 0x5D) {
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x35, a0, 0, 0, 0, 0);
        cHeatSys_AddHeatGage(D_005CB000, 0, 16.0f);
    }
    switch (s1->step) {
    case 0:
    {
        char *e;

        pl00_catchTarget(s1, 0);
        e = (char *)pl->held;
        pl->unk1588 = 0.0f;
        if (e != 0) {
            struct VtEnt *vt = *(struct VtEnt **)(e + 0x214);
            float *pos = *(float **)((char *)s1 + 0xF0);
            void *r = ((void *(*)(void *))vt[13].pfn)(e + vt[13].delta);
            float d = capVu0MagnitudeXZ(pos, r) - 1.20000005f;
            if (pl->comboSlot == 0 && pl->unk61F != 0) {
                if (1.0f < d) d = 1.0f;
            } else {
                if (0.5f < d) d = 0.5f;
            }
            if (0.0f < d)
                pl->unk1588 = d * 0.150000006f;
        }
        PREV_MOVE = MOVE;
        if (pl->comboSlot == 0)
            PREV_MOVE = 0x72;
        MOVE = ComboObj_startNext((pl00 *)s1);
        s1->stepArg = 0;
        if (MOVE == 0x2D) {
            s1->stepArg = 1;
            s1->hitFlash = 5.0f;
            pl->unk1588 = 0.0f;
        }
        pl->unk15C4 = 0.0f;
        pl->unk15B0 = 1;
        pl->stepScale = 1.0f;
        pl->unk15B8 = 1;
        COMBO_WINDOW = 0xA;
        pl->stepCount = 0;
        s1->unk568 = 999;
        s1->unk56A = 0;
        switch (MOVE) {
        case 0x55:
        case 0x6E:
        case 0x6F:
        case 0x70:
        case 0x71:
            InitRenderStruct_2A8608(s1, 0, 0x26, 2, 2, 0);
            break;
        case 0x44:
            s1->unk56A = 999;
            InitRenderStruct_2A8608(s1, 0, 0x43, 2, 2, 0);
            break;
        }
        SLIDE_EXTRA = 0.5f;
        s1->step++;
    }
        /* fallthrough */
    case 1:
        if (s1->seqFlags & 1)
            s1->unk56A = 0;
        if (s1->unk56A != 0) {
            s1->unk56A--;
            pl->unk15F4 |= 0x800;
        }
        if (MOVE == 0x44)
            func_00124EC0(s1);
        if (s1->unk568 != 0) {
            s1->unk568--;
            InvokeVirtualAtField214AndForward_124E68(s1, 0.196349546f);
        }
        if (pl->held != 0)
            pl->unk648 = 0x14;
        s1->speedRate = 1.0f;
        pl->unk5DC = 1.0f;
        if ((s1->seqFlags & 0x80) && pl->unk15B0 != 0) {
            switch (MOVE) {
            default:
                break;
            case 0x2E:
            case 0x44:
            case 0x63:
                if (pl->unk15C4 <= 0.0f)
                    pl->unk15C4 = 1.0f;
                break;
            case 0x55:
            case 0x6E:
            case 0x6F:
            case 0x70:
            case 0x71:
                if (pl->unk15C4 <= 0.0f)
                    pl->unk15C4 = 4.0f;
                break;
            }
        }
        if (pl->unk15C4 > 0.0f && pl->unk15B0 != 0) {
            if (pl->stepCount == 0) {
                pl->stepCount = 1;
                switch (MOVE) {
                case 0x2E:
                case 0x63:
                    InitRenderStruct_2A8608(s1, 0, 0x26, 2, 2, 0);
                    break;
                case 0x44:
                    InitRenderStruct_2A8608(s1, 0, 0x26, 2, 2, 0);
                    break;
                }
            }
            if (D_007474A0 & 0xD0) {
                switch (MOVE) {
                case 0x2E:
                case 0x63:
                default:
                                        s1->speedRate = 0.025f;
                    pl->unk5DC = 0.025f;
                    pl->unk15C4 = pl->unk15C4 - 0.025f;
                    break;
                case 0x44:
                    s1->speedRate = 0.1f;
                    pl->unk5DC = 0.1f;
                    pl->unk15C4 = pl->unk15C4 - 0.025f;
                    break;
                case 0x55:
                case 0x6E:
                case 0x6F:
                case 0x70:
                case 0x71:
                    s1->speedRate = 0.1f;
                    pl->unk5DC = 0.1f;
                    pl->unk15C4 = pl->unk15C4 - 0.1f;
                    break;
                }
                SetMotionStep(s1, s1->speedRate);
                pl->stepScale = pl->stepScale + 0.05f;
                if (pl->unk15C4 <= 0.0f)
                    pl->stepScale = pl->stepScale + 1.0f;
                if (pl->stepScale >= 1.1f && pl->unk15B8 != 0) {
                    pl->unk15B8 = 0;
                    pl->unk1620 = cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x11B, a0, 0, 0, 0, 0);
                }
            } else {
                pl->unk15C4 = 0.0f;
                pl->unk15B0 = 0;
            }
            if (pl->unk15C4 <= 0.0f)
                pl->unk15B0 = 0;
        } else {
            if (s1->seqFlags & 3)
                KillEffect(Getplayer(), 2, 2);
            if (pl->stepCount != 0) {
                pl->stepCount = 0;
                if (pl->stepScale >= 2.5f) {
                    switch (MOVE) {
                    case 0x2E:
                    case 0x55:
                    case 0x63:
                    case 0x6E:
                        KillEffect(Getplayer(), 2, 2);
                        SetEffect(0, 0x27, a0, 0, -1, EFFECT_FOLLOW_OWNER);
                        break;
                    case 0x6F:
                        KillEffect(Getplayer(), 2, 2);
                        SetEffect(0, 0x27, a0, 0, -1, EFFECT_FOLLOW_OWNER);
                        break;
                    case 0x70:
                        KillEffect(Getplayer(), 2, 2);
                        SetEffect(0, 0x27, a0, 0, -1, EFFECT_FOLLOW_OWNER);
                        break;
                    case 0x71:
                        KillEffect(Getplayer(), 2, 2);
                        SetEffect(0, 0x65, a0, 0, -1, EFFECT_FOLLOW_OWNER);
                        break;
                    }
                }
                cSnd_SeStop(&D_005FEE00, pl->unk1620);
                pl->unk1620 = 0;
            }
        }
        if (moveMotion(s1) != 0) {
            pl00_clearMotionCam(s1, 1, 0);
            s1->mode = 0;
            s1->phase = 0;
            s1->step = 0;
            s1->stepArg = 0;
        }
        {
            float z = s1->nullSpeed.z + pl->unk1588;
            float decay = 0.9f;

            s1->nullSpeed.z = z;
            pl->unk1588 = pl->unk1588 * decay;
            if (MOVE == 0x63 && (s1->seqFlags & 0x200)) {
                float k = SLIDE_EXTRA;
                s1->nullSpeed.z = z + k;
                SLIDE_EXTRA = k * decay;
            }
        }
        {
            char *e = (char *)pl->held;
            if (e != 0 && s1->stepArg == 0) {
                struct VtEnt *vt = *(struct VtEnt **)(e + 0x214);
                float *pos = *(float **)((char *)s1 + 0xF0);
                void *r = ((void *(*)(void *))vt[13].pfn)(e + vt[13].delta);
                if (capVu0MagnitudeSqXZ(pos, r) < 1.21000004f) {
                    *(int *)&s1->nullSpeed.x = 0;
                    *(int *)&s1->nullSpeed.z = 0;
                }
            }
        }
        cObjBase_addNullSpeed_Rotation(s1, 1.0f);
        if (s1->stepArg != 0)
            cObjBase_addNullSpeed(s1, 1.5f);
        else
            cObjBase_addNullSpeed(s1, 1.0f);
        break;
    }
    if (s1->seqFlags & 0x10) {
        if (COMBO_WINDOW != 0) {
            COMBO_WINDOW = *(unsigned short *)&COMBO_WINDOW - 1;
        } else {
            pl->comboSlot = 0;
            pl->comboSet = 0;
        }
    }
    CHARGE_OUT = pl->stepScale;
    switch (MOVE) {
    default:
        break;
    case 0x2E:
    case 0x63:
        if (pl->stepScale >= 2.5f) {
            Obj0000_Set_Fields_1668_1660_1670_1678_1680_10A408((pl00 *)s1, pl->moveA,
                                                               pl->unk1660[0], 0xD, 0, 0x123);
            Obj0000_Set_Fields_166C_1664_1674_167C_Short_1682_10A420(a0, pl->moveB, pl->unk1660[1],
                                                                     0xD, 0, 0x123);
        }
        break;
    case 0x55:
    case 0x6E:
    case 0x6F:
    case 0x70:
    case 0x71:
        Obj0000_Set_Fields_1668_1660_1670_1678_1680_10A408((pl00 *)s1, pl->moveA, 0xA, 0xA, 0,
                                                           0x123);
        Obj0000_Set_Fields_166C_1664_1674_167C_Short_1682_10A420(a0, pl->moveB, 0xA, 0xA, 0, 0x123);
        if (CHARGE_OUT < 1.5f) {
            Obj0000_Set_Fields_1668_1660_1670_1678_1680_10A408((pl00 *)s1, pl->moveA, 0xA, 8, 0,
                                                               0xA);
            Obj0000_Set_Fields_166C_1664_1674_167C_Short_1682_10A420(a0, pl->moveB, 0xA, 8, 0, 0xA);
        }
        if (2.5f < CHARGE_OUT) {
            Obj0000_Set_Fields_1668_1660_1670_1678_1680_10A408((pl00 *)s1, pl->moveA, 0xA, 9, 0,
                                                               0x123);
            Obj0000_Set_Fields_166C_1664_1674_167C_Short_1682_10A420(a0, pl->moveB, 0xA, 9, 0,
                                                                     0x123);
        }
        break;
    }
    func_0010A438(s1);
    if (s1->seqFlags & 3) {
        pl->comboStage = 1;
    } else {
        if (pl->comboStage != 0) {
            if (++pl->comboTicks >= 5)
                pl->comboTicks = 4;
            pl->moveA = pl->moveB = D_003BC7D0[MOVE][pl->comboTicks];
        }
        pl->comboStage = 0;
    }
    if (func_00123938(s1, 1) != 0) {
        pl00_clearMotionCam(s1, 1, 0);
        return;
    }
    if (pl->unk1618 != 0)
        pl->unk1603 = 2;
}
