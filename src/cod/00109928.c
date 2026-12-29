/* sn-2.95.3-136 matched TU. */
#include "godhand/criStm.h"
#include "godhand/pl00.h"
#include "godhand/pl00Fn.h"
#include "godhand/cGameObj.h"
#include "godhand/cEm00.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cObjBase.h"
#include "godhand/cSnd.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEmManage.h"
#include "godhand/gameWork.h"
#include "godhand/rand.h"
#include "godhand/effectPos.h"
#include "godhand/newlibStdlib.h"
#include "godhand/cDamageUnit.h"
#include "godhand/globals.h"

/* The player's reaction to the hit in self->damage. It does nothing while bit 3 of
 * D_00747A2C.unk00 is set, when cEm00_areaHitCheck hits, with no hit, with bit 0 of its hitFlags
 * clear, or while hitFlash is above 0. It takes the power off through func_0012C0F8, lowers the
 * game level points if the power is above 0, and starts the sounds and effects of the attack kind.
 * It also resets comboTimer, stops the sound at unk1620, sets hitFlash to 3, calls func_00126770,
 * clears the motion camera and, for kinds 0x48, 0x52 and 0x55, calls cEmManage_SetPlBombHit. With
 * no hp left it enters mode 2. Otherwise, unless unk15F4 bit 0x800 is set, it enters mode 1,
 * raising the counts unk5F4 and unk5F8 for many kinds (kind 0x50: mode 0 phase 0x46). */
__attribute__((section(".text.func_00109928")))
void func_00109928(pl00 *self)
{
    /* 64 bits: retail shifts the flag word with dsrl (0x109938). Without these two locals, 615 for
     * 616 instructions. */
    unsigned long sysFlags = D_00747A2C.unk00;
    unsigned long noHit = (sysFlags >> 3) & 1;
    cDamageTake *dmg;
    cGameObj *attacker;
    cGameObj *owner;
    cGameObj *em;
    cOmBase *child;
    int frame[3];
    int power;

    if (noHit != 0) {
        return;
    }
    /* (cEm00 *): the check takes an enemy; on the player it uses the same offsets 0x15D0 and
     * 0x15E0 (0x12CAFC, 0x12CB4C). */
    if (cEm00_areaHitCheck((cEm00 *)self) != 0) {
        return;
    }
    dmg = self->damage;
    if (dmg == 0) {
        return;
    }
    {
        /* 64 bits: retail loads the word with lwu (0x109978). Tested directly, 1 word of 616
         * differs. */
        unsigned long hitFlags = dmg->hitFlags;

        if (!(hitFlags & 1)) {
            return;
        }
    }
    if (self->base.hitFlash > 0.0f) {
        return;
    }

    attacker = dmg->attacker;
    self->comboTimer = 0;
    power = dmg->power;
    self->unk160C = 0;
    switch (cDamageTake_kind(dmg)) {
    case 0x37: /* the table starts at 0x37; without this case, 2 words of 616 differ */
        break;
    case 0x3E:
    case 0x3F:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x48:
    case 0x52:
    case 0x55:
        self->unk160C = power / 4;
        power -= power / 4;
        break;
    case 0x54:
        power = 100;
        break;
    default:
        break;
    }
    func_0012C0F8(self, power);

    if (power > 0) {
        switch (cDamageTake_kind(self->damage)) {
        case 0x37:
        case 0x38:
        case 0x3D:
            cCoreSave_addGameLevelPoint(&D_00569B70, -0xA0);
            break;
        /* Listed for retail's jump table: without them, 613 for 616 instructions. */
        case 0x44:
        case 0x45:
        case 0x46:
        default:
            cCoreSave_addGameLevelPoint(&D_00569B70, -0x140);
            break;
        }
    }

    {
        /* (struct cObj *): the sound call takes the cObj the player and attacker start with. */
        int seNo; /* without it, 617 for 616 instructions */

        owner = self->damage->attacker;
        seNo = self->damage->unk44;
        if (~self->damage->unk40) {
            cSnd_SeCall_2CBA48(&D_005FEE00, self->damage->unk40, seNo, (struct cObj *)self,
                               (struct cObj *)owner, 0, 0, 0);
        } else {
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x6E, (struct cObj *)self, 0, 0, 0, 0);
        }
    }

    em = self->damage->attacker;
    switch (cDamageTake_kind(self->damage)) {
    case 0x3A:
    case 0x3B:
        if (em != 0 && func_003A5678(D_0041B940, em->kindName) == 0) {
            /* (cEm00 *): the name compare above says it is an enemy. */
            struct cOmWeapon *weapon = ((cEm00 *)em)->unk6EC;

            if (weapon != 0 && (weapon->base.actorId == 0x363 || weapon->base.actorId == 0x3B7)) {
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x137, (struct cObj *)self, 0, 0, 0, 0);
            }
        }
        break;
    default:
        break;
    }

    cSnd_SeStop(&D_005FEE00, self->unk1620);
    self->unk1620 = 0;
    if (self->damage->kind == 0x55) {
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x12B, (struct cObj *)self, 0, 0, 0, 0);
    }

    switch (cDamageTake_kind(self->damage)) {
    default:
        child = cOmBase_childAt((cOmBase *)self, frame, 4);
        if (child != 0) {
            SetEffectPos(0, 3, 0, child->pos, 1.0f, -1);
        }
        break;
    case 0x38:
    case 0x39:
        SetEffect(0, 0x4B, (cObj *)self, 0, -1, EFFECT_FOLLOW_OWNER);
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x12B, (struct cObj *)self, 0, 0, 0, 0);
        break;
    case 0x4A:
        SetEffect(0x58, 0x2A, 0, 0, -1, EFFECT_FOLLOW_OWNER);
        if (attacker != 0) {
            cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(attacker) + 0x1F, (struct cObj *)self,
                               (struct cObj *)owner, 0, 0, 0);
        }
        break;
    case 0x4B:
        SetEffect(0xA8, 0xE, 0, 0, -1, EFFECT_FOLLOW_OWNER);
        if (attacker != 0) {
            cSnd_SeCall_2CBA48(&D_005FEE00, 1, 0x36, (struct cObj *)self, (struct cObj *)owner,
                               0, 0, 0);
        }
        break;
    case 0x4C:
        SetEffect(0x63, 0xE, 0, 0, -1, EFFECT_FOLLOW_OWNER);
        if (attacker != 0) {
            cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(attacker) + 0x1F, (struct cObj *)self,
                               (struct cObj *)owner, 0, 0, 0);
        }
        break;
    case 0x4D:
        SetEffect(0xBD, 4, 0, 0, -1, EFFECT_FOLLOW_OWNER);
        if (attacker != 0) {
            cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(attacker) + 0x25, (struct cObj *)self,
                               (struct cObj *)owner, 0, 0, 0);
        }
        break;
    }

    self->base.hitFlash = 3.0f;
    func_00126770(self);
    pl00_clearMotionCam(self, 0, 0);
    switch (cDamageTake_kind(self->damage)) {
    case 0x48:
    case 0x52:
    case 0x55:
        cEmManage_SetPlBombHit(&D_005864F0);
        break;
    default:
        break;
    }

    if (self->base.hp <= 0) {
        switch (cDamageTake_kind(self->damage)) {
        case 0x3B:
        case 0x3E:
        case 0x48:
        case 0x52:
        case 0x54:
        case 0x55:
            cGameObj_setPhase(&self->base, 2, 1, 0);
            break;
        case 0x41:
            cGameObj_setPhase(&self->base, 2, 1, 1);
            break;
        case 0x42:
            cGameObj_setPhase(&self->base, 2, 1, 2);
            break;
        case 0x43:
            cGameObj_setPhase(&self->base, 2, 1, 3);
            break;
        case 0x44:
            cGameObj_setPhase(&self->base, 2, 1, 4);
            break;
        case 0x45:
            cGameObj_setPhase(&self->base, 2, 1, 5);
            break;
        case 0x46:
            cGameObj_setPhase(&self->base, 2, 1, 6);
            break;
        case 0x3F:
            cGameObj_setPhase(&self->base, 2, 1, irand() % 3 + 2);
            break;
        case 0x37:
        default:
            cGameObj_setPhase(&self->base, 2, 0, 0);
            break;
        }
        return;
    }

    if (self->unk15F4 & 0x800) {
        return;
    }
    switch (cDamageTake_kind(self->damage)) {
    case 0x3C:
    case 0x40:
        self->unk5F4 += 100;
        break;
    case 0x38:
    case 0x39:
        self->unk5F4 += 0x32;
        break;
    default:
        break;
    }

    switch (cDamageTake_kind(self->damage)) {
    case 0x37:
    default:
        self->unk5F8 += 0x96;
        self->unk5F4 += 0x28;
        if (self->unk5F4 >= 0x82) {
            self->unk5F4 = 0;
            cGameObj_setPhase(&self->base, 1, 6, 0);
        } else {
            cGameObj_setPhase(&self->base, 1, 1, 0);
        }
        break;
    case 0x3D:
        self->unk5F8 += 0x96;
        self->unk5F4 += 0x14;
        if (self->unk5F4 >= 0x82) {
            self->unk5F4 = 0;
            cGameObj_setPhase(&self->base, 1, 6, 0);
        } else {
            cGameObj_setPhase(&self->base, 1, 0, 0);
        }
        break;
    case 0x49:
        cGameObj_setPhase(&self->base, 1, 2, 0);
        break;
    case 0x39:
    case 0x3B:
    case 0x3E:
    case 0x48:
    case 0x52:
    case 0x54:
    case 0x55:
        self->unk5F8 += 0x96;
        self->unk5F4 += 100;
        cGameObj_setPhase(&self->base, 1, 3, 0);
        break;
    case 0x41:
        self->unk5F8 += 0x96;
        self->unk5F4 += 100;
        cGameObj_setPhase(&self->base, 1, 3, 1);
        break;
    case 0x42:
        self->unk5F8 += 0x96;
        self->unk5F4 += 100;
        cGameObj_setPhase(&self->base, 1, 3, 2);
        break;
    case 0x43:
        self->unk5F8 += 0x96;
        self->unk5F4 += 100;
        cGameObj_setPhase(&self->base, 1, 3, 3);
        break;
    case 0x44:
        self->unk5F8 += 0x96;
        self->unk5F4 += 100;
        cGameObj_setPhase(&self->base, 1, 3, 4);
        break;
    case 0x45:
        self->unk5F8 += 0x96;
        self->unk5F4 += 100;
        cGameObj_setPhase(&self->base, 1, 3, 5);
        break;
    case 0x46:
        self->unk5F8 += 0x96;
        self->unk5F4 += 100;
        cGameObj_setPhase(&self->base, 1, 3, 6);
        break;
    case 0x3F:
        self->unk5F8 += 0x96;
        self->unk5F4 += 100;
        cGameObj_setPhase(&self->base, 1, 3, irand() % 3 + 3);
        break;
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
        cGameObj_setPhase(&self->base, 1, 1, 0);
        break;
    case 0x4E:
        self->unk5F4 = 0;
        cGameObj_setPhase(&self->base, 1, 5, 0);
        break;
    case 0x53:
        self->unk5F8 += 0x96;
        self->unk5F4 += 100;
        cGameObj_setPhase(&self->base, 1, 1, 0);
        break;
    case 0x51:
        self->base.hitFlash = 15.0f;
        self->unk5F4 = 0;
        cGameObj_setPhase(&self->base, 1, 6, 0);
        break;
    case 0x50:
        cGameObj_setPhase(&self->base, 0, 0x46, 0);
        break;
    }
}
