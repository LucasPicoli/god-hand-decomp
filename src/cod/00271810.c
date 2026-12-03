/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cObjBase.h"
#include "godhand/cEmManage.h"
#include "godhand/cSnd.h"
#include "godhand/cCoreSave.h"
#include "godhand/player.h"
#include "godhand/gameWork.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"
#include "godhand/effectPos.h"

extern int irand(void);
extern int Obj0000_Get_Field_5FC_NE_Zero_12C748(char *a0);

/* An enemy's hit effects. A take of kind 0x55 plays sound 0x12B. Enemies
 * 0x207, 0x240, 0x249, 0x24A and 0x24E, and any other enemy hit by a take of
 * kind 0x34 or 0x35, start effect (0x58, 0x9E) with sound 0x12B; enemies 0x275
 * and 0x276 start (0xCD, 0x16) with it. A take of kind 0x23 (read with no
 * null check, as retail does) then ends it: spark (0, 0xC) on one of eight
 * parts picked at random (nothing when the model lacks it), or, for enemies
 * 0x260, 0x264, 0x265 and 0x26A, at a random point in front of the player.
 * Otherwise the spark goes at the point func_00271518 gives: (0, 0xC) while
 * the enemy manager's slotWait runs, with sound 0x121 when D_005CB010 or the
 * player's 0x5FC word is set; with seqFlags 0x100, the big spark (0x58, 0x12)
 * unless cEmManage_CkBigHitEffWait says wait, and sound 1, both skipped when
 * GameWork.unk590 has 0x800 or emFlags2 has 0x8000, then (0, 0x40) and sound
 * 0x121; with D_005CB010 or the player's 0x5FC set, (0, 0x40) and 0x121;
 * else (0, 0x40) for costumes 1, 3, 5 and 7 and (0x58, 0x10) for the rest. */
__attribute__((section(".text.func_00271810")))
void func_00271810(cEm00 *self)
{
    cVec pos __attribute__((aligned(16)));
    cEffectParam param;
    int frame[3];               /* cOmBase_childAt's dead count store: 12 bytes at sp+0x90 */
    cGameObj *pl;
    cOmBase *part;

    pl = Getplayer();
    cVec_zero(&pos);
    cEffectParam_init(&param);
    param.size = self->scale.y;
    param.unk70 = 0;
    param.unk72 = 0;
    param.unk74 = 0;
    param.unk78 = 0;
    if (self->unk698 != 0 && ((cDamageTake *)self->unk698)->kind == 0x55)
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x12B, (cObj *)self, 0, 0, 0, 0);
    switch (self->emNo) {
    default:
        if (self->unk698 != 0) {
            switch (((cDamageTake *)self->unk698)->kind) {
            case 0x34:
            case 0x35:
                SetEffect(0x58, 0x9E, (cObj *)self, &param, -1, EFFECT_FOLLOW_OWNER);
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x12B, (cObj *)self, 0, 0, 0, 0);
                break;
            }
        }
        break;
    case 0x207:
    case 0x240:
    case 0x249:
    case 0x24A:
    case 0x24E:
        SetEffect(0x58, 0x9E, (cObj *)self, &param, -1, EFFECT_FOLLOW_OWNER);
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x12B, (cObj *)self, 0, 0, 0, 0);
        break;
    case 0x275:
    case 0x276:
        SetEffect(0xCD, 0x16, (cObj *)self, &param, -1, EFFECT_FOLLOW_OWNER);
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x12B, (cObj *)self, 0, 0, 0, 0);
        break;
    }
    if (((cDamageTake *)self->unk698)->kind == 0x23) {
        switch (self->emNo) {
        default:
            switch (irand() & 7) {
            case 0:
            default:    /* unreachable (& 7); retail's bound check at 0x271A58 lands on case 0: 35 words off without */
                part = cOmBase_childAt((cOmBase *)self, frame, 1);
                break;
            case 1:
                part = cOmBase_childAt((cOmBase *)self, frame, 2);
                break;
            case 2:
                part = cOmBase_childAt((cOmBase *)self, frame, 3);
                break;
            case 3:
                part = cOmBase_childAt((cOmBase *)self, frame, 4);
                break;
            case 4:
                part = cOmBase_childAt((cOmBase *)self, frame, 9);
                break;
            case 5:
                part = cOmBase_childAt((cOmBase *)self, frame, 15);
                break;
            case 6:
                part = cOmBase_childAt((cOmBase *)self, frame, 18);
                break;
            case 7:
                part = cOmBase_childAt((cOmBase *)self, frame, 22);
                break;
            }
            if (part == 0)
                return;
            cVec_copy3(&pos, part->pos);
            pos.x += fRand1_1() * 0.1f;
            pos.y += fRand1_1() * 0.1f;
            pos.z += fRand1_1() * 0.1f;
            SetEffectPos(0, 0xC, 0, &pos, 1.0f, -1);
            break;
        case 0x260:
        case 0x264:
        case 0x265:
        case 0x26A:
            pos.x = fRand1_1() * 0.3f;
            pos.y = fRand1_1() * 0.2f + 1.5f;
            pos.z = fRand1_1() * 0.3f + 0.5f;
            cVec_applyMatrix(&pos, pl->mtx);
            SetEffectPos(0, 0xC, 0, &pos, 1.0f, -1);
            break;
        }
        return;
    }
    func_00271518(self, &pos);
    if (D_005864F0.slotWait > 0) {
        SetEffectPos(0, 0xC, 0, &pos, 1.0f, -1);
        if (D_005CB010 != 0 || Obj0000_Get_Field_5FC_NE_Zero_12C748((char *)pl))
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x121, (cObj *)self, 0, 0, 0, 0);
        return;
    }
    if (self->seqFlags & 0x100) {
        if ((D_007474A0.unk590 & 0x800) == 0 && (self->emFlags2 & 0x8000) == 0) {
            if (cEmManage_CkBigHitEffWait(&D_005864F0) == 0)
                SetEffectPos(0x58, 0x12, 0, &pos, 1.0f, -1);
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 1, (cObj *)self, 0, 0, 0, 0);
        }
        SetEffectPos(0, 0x40, 0, &pos, 1.0f, -1);
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x121, (cObj *)self, 0, 0, 0, 0);
        return;
    }
    if (D_005CB010 != 0 || Obj0000_Get_Field_5FC_NE_Zero_12C748((char *)pl)) {
        SetEffectPos(0, 0x40, 0, &pos, 1.0f, -1);
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x121, (cObj *)self, 0, 0, 0, 0);
        return;
    }
    switch (cCoreSave_getCostumeNo(&D_00569B70)) {
    case 1:
    case 3:
    case 5:
    case 7:
        SetEffectPos(0, 0x40, 0, &pos, 1.0f, -1);
        break;
    case 0:
    case 2:
    case 4:
    case 6:
    default:
        SetEffectPos(0x58, 0x10, 0, &pos, 1.0f, -1);
        break;
    }
}
