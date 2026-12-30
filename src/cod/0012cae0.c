/* sn-2.95.3-136 matched TU. */

#include "godhand/cEm00.h"
#include "godhand/cSceAtManager.h"
#include "godhand/cFont.h"
#include "godhand/cMessCommon.h"
#include "godhand/cSnd.h"
#include "godhand/globals.h"
#include "godhand/cObjBase.h"
#include "godhand/cIDManager.h"
#include "godhand/gameWork.h"
#include "godhand/cMessDrawFontCode.h"

/* Switches the window's voice to the sound data found for its owner: ends the old
 * voice, reserves a slot for the new data, then resets 0x88, copies cmd and
 * cmdTime to nextCode and penB and counts the code. */
__attribute__((section(".text.cSndSeTrack_switchSoundData")))
void cSndSeTrack_switchSoundData(cMessageWin *self)
{
    void *data;
    if (self->owner == 0) {
        data = 0;
    } else {
        data = SearchData(self->owner->packed, D_0044B1E0, 0);
    }
    /* (void *): voice holds the sound data's address as a word */
    if (data != (void *)self->voice) {
        if (self->voice != 0) {
            cSndSeVoice_CheckEnd(&D_005FEE00, self->voiceId);
        }
        if (data != 0) {
            self->voiceId = cSnd_ReserveSeSlot(&D_005FEE00, data);
        }
        /* (int): the same word */
        self->voice = (int)data;
    }
    /* both arms are identical: the owner test only keeps retail's reload of the owner pointer */
    if (self->owner != 0) {
        self->unk88 = 0xFFFF;
    } else {
        self->unk88 = 0xFFFF;
    }
    self->penB = self->cmdTime;
    /* (unsigned short *): the command is a run of 16-bit codes */
    self->nextCode = (unsigned short *)self->cmd;
    self->codeNum++;
}

#define GAME_FLAG_BIT3    3             /* bit of D_00747A2C.unk00 that blocks the hit */
#define HIT_COOLDOWN      90.0f
#define HIT_EFFECT_ID     0x4B
#define MODE_HIT          1
#define PHASE_HIT         7
#define HIT_DAMAGE        0x19
#define VITAL_LOW         11

/* Area hit on the enemy: skipped while a countdown or a hit flash runs or
 * game flag bit 3 is set. When the enemy's position lies in an area unit it
 * starts the 90 frame countdown, spawns the hit effect in mode 5, takes 25
 * hit points (down to 1, or to 0 when it had 10 or less) and switches to
 * phase 7. Returns 1 when it hit. */
__attribute__((section(".text.cEm00_areaHitCheck")))
int cEm00_areaHitCheck(cEm00 *self)
{
    int hit;
    int ok; /* one register serves the mode store and the return value */
    unsigned long gameFlags;
    unsigned long bit3;

    if (0.0f < self->hitWait)
        return 0;
    if (0.0f < self->hitFlash)
        return 0;
    gameFlags = D_00747A2C.unk00;
    bit3 = gameFlags >> GAME_FLAG_BIT3;
    if ((unsigned char)(bit3 & 1))
        return 0;
    hit = FindNodeByHit_2C2490(&D_005FEA60, self->pos, &self->hitPos);
    if (hit == 1) {
        self->hitWait = HIT_COOLDOWN;
        if (ROOM_AREA(D_00747A2C.room) == 5)
            SetEffect(0, HIT_EFFECT_ID, (cObj *)self, 0, -1, EFFECT_FOLLOW_OWNER);
        if (self->hp >= VITAL_LOW) {
            self->hp = self->hp - HIT_DAMAGE;
            if (self->hp <= 0)
                self->hp = hit;
        } else {
            self->hp = 0;
        }
        self->phase = PHASE_HIT;
        self->stepArg = 0;
        self->step = 0;
        ok = MODE_HIT;
        self->mode = ok;
        return ok;
    }
    return 0;
}

#define CMD_FRAME_TICKS    0x1E     /* script ticks per frame */
#define CMD_SEC_TICKS      0x384    /* script ticks per second */

/* Length in script ticks of one command: 0x1E for plain data, 0 for most kinds, and for the wait kinds a count taken
 * from the command, the message manager or the last set length (0x8700 sets it and takes no
 * time). */
__attribute__((section(".text.cScriptCmd_getTicks")))
int cScriptCmd_getTicks(ScriptCmd *cmd)
{
    int kind; /* signed: retail compares the kind with slt, not sltu */

    if ((cmd->code >> 15) != 0) {
        kind = cmd->code & 0xFF00;
        switch (kind) {
        case 0xA400:
            return (cmd->arg * CMD_SEC_TICKS) & 0xFFFC;
        case 0xA900:
            return (D_003C23A8 * CMD_SEC_TICKS) & 0xFFFC;
        case 0x8000:
        case 0xA000:
        case 0xA100:
        case 0xA300:
        case 0xA500:
            return 0;
        /* the order of these arms is retail's layout: the zero-time kinds sit before the 0x93xx arms */
        default:
            return 0;
        case 0x9300:
            return (func_002AF348(
                D_003C23A4->word[cmd->arg]) * CMD_FRAME_TICKS) & 0xFFFE;
        case 0x9400:
            return (func_002AF380(
                D_003C23A4->half) * CMD_FRAME_TICKS) & 0xFFFE;
        case 0x8700:
            D_003C23A8 = cmd->arg;
            return 0;
        }
    } else {
        return CMD_FRAME_TICKS;
    }
}

/* Registers texture `res` with its `info` in slot `idx`, after checking that
 * every size and count in both is nonzero, and turns the offsets in the two
 * entry lists into addresses once (the CFONTTEX_FIXED flag marks it done). */
__attribute__((section(".text.cFont_setTextureAddr")))
void cFont_setTextureAddr(cFont *self, int idx, cFontTexRes *res, cFontTexInfo *info)
{
    cFontTexEnt *ent;
    char *base;
    unsigned int i;

    if (res == 0 || info == 0)
        return;
    if (info->h0 == 0 || info->h2 == 0 || info->h4 == 0 || info->b6 == 0 || info->b7 == 0)
        return;
    if (res->flags == 0 || res->w4 == 0 || res->w6 == 0 || res->offA == 0 || res->offB == 0)
        return;
    self->slot[idx].res = res;
    self->slot[idx].info = info;
    self->slot[idx].h8 = info->h2;
    self->slot[idx].hA = info->h4;
    self->slot[idx].hC = info->b6;
    self->slot[idx].hE = info->b7;
    if ((int)res->flags < 0)
        return;
    base = (char *)res + res->offA;
    for (i = 0, ent = (cFontTexEnt *)base; i < res->numA; i++, ent++)
        ent->addr += (int)base;
    ent = (cFontTexEnt *)((char *)res + res->offB);
    base = (char *)ent;
    for (i = 0; i < res->numB; i++, ent++)
        ent->addr += (int)base;
    res->flags |= CFONTTEX_FIXED;
}
