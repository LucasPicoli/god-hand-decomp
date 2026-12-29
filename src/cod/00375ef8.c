/* SN ProDG ee-gcc 2.95.3 matched TU. */
#include "godhand/sndTiming.h"
#include "godhand/SndSlot.h"
#include "godhand/seqNode.h"

/* The cue functions here: a script command (slot->pc) starts or changes a cue of its slot. */
void InitRandFields_3768B0(SndSlot *slot, SndCueSlot *cue);
int BuildSlotEntry_376200(SndVoice *v);

__attribute__((section(".text.GetSoundEntryStatus_375EF8")))
int GetSoundEntryStatus_375EF8(int id) {
    SndSlot *slot;
    int r;
    if (SndVoice_find(id) != 0) return 1;
    slot = func_00376A90(id);
    if (!slot) return 0;
    r = 2;
    if (slot->state & SND_SLOT_FADE) r = 6;
    return r;
}

/* Clear the pending lump bits of the kind 4 nodes, and pass each one's mode to those nodes. */
__attribute__((section(".text.ClearEventFlagsPending_375FA0")))
void ClearEventFlagsPending_375FA0(void) {
    SndTiming *sys = &D_0076A790;
    unsigned short v;
    v = sys->lumpFlag;
    if (v & SNDSYS_LUMP_KIND4_MODE1) {
        sys->lumpFlag = v & ~SNDSYS_LUMP_KIND4_MODE1;
        SeqNode_setSubByKind(4, 1);
        v = sys->lumpFlag;
    }
    if (v & SNDSYS_LUMP_KIND4_MODE2) {
        sys->lumpFlag = v & ~SNDSYS_LUMP_KIND4_MODE2;
        SeqNode_setSubByKind(4, 2);
    }
}

__attribute__((section(".text.ClearPendingEntries_376008")))
void ClearPendingEntries_376008(void) {
    SndVoice *v = D_0076F050;
    int i = SND_VOICE_NUM - 1;
    do {
        if (v->active != 0) {
            if (v->flags & SND_VOICE_FLAG_SKIP) {
                BuildSlotEntry_376200(v);
            } else {
                SndSlot_startFromDesc(v);
            }
            v->active = 0;
        }
        v++;
    } while (--i >= 0);
}

__attribute__((section(".text.BuildSlotEntry_376200")))
int BuildSlotEntry_376200(SndVoice *v) {
    SndSlot *slot;
    slot = func_00376A90(v->id);
    if (slot == 0) return -1;
    if (v->cmd == 0) {
        SetSlotEntry_376260(slot, v);
    } else {
        cmdParaChg(slot, v);
    }
    return 0;
}

__attribute__((section(".text.ClearInvalidEntry_376400")))
void ClearInvalidEntry_376400(SndSlot *slot) {
    if (func_0037D0A8(slot->id) == 0) {
        slot->state = 0;
        slot->id = 0;
    }
}

__attribute__((section(".text.BuildLinkedEntry_376510")))
int BuildLinkedEntry_376510(SndSlot *slot, SndCueSlot *cue) {
    unsigned short flags = cue->flags;
    if (flags & 1) {
        if ((flags & SNDCUE_F_FIRED) == 0) {
            return 0;
        }
    }
    cue->flags = 1;
    cue->sndId = SdeSndIdNew();
    cue->blkNo = slot->blkNo;
    cue->reqNo = slot->pc->reqNo;
    InitRandFields_3768B0(slot, cue);
    return 0;
}

__attribute__((section(".text.BuildMsgNode_376588")))
int BuildMsgNode_376588(SndSlot *slot, SndCueSlot *cue) {
    SeqCmd *c = func_0037D170();
    if (c == 0) {
        return 0;
    }
    c->used = 1;
    c->owner = cue->sndId;
    c->slotId = slot->id;
    c->flags = SEQCMD_F_STOP;
    c->mask = 4;
    c->arg = -1;
    c->all = 0;
    c->link = slot->workId;
    c->trkId = cue->workId;
    SdeSsqVexeComParaSet(slot, c);
    return 0;
}

__attribute__((section(".text.BuildHitMsgNode_376618")))
int BuildHitMsgNode_376618(SndSlot *slot, SndCueSlot *cue) {
    SeqCmd *c;
    InitRandFields_3768B0(slot, cue);
    c = func_0037D170();
    if (c == 0) {
        return 0;
    }
    c->used = 1;
    c->owner = cue->sndId;
    c->slotId = slot->id;
    c->flags = SEQCMD_F_STOP;
    c->mask = 4;
    c->all = 1;
    c->arg = 0;
    c->link = slot->workId;
    c->trkId = cue->workId;
    SdeSsqVexeComParaSet(slot, c);
    c->tbl.paraChg = 0xD;
    c->tbl.steVol = cue->podVol;
    c->tbl.srdVol = cue->podVol;
    c->tbl.stePan = cue->podPan;
    c->tbl.dopPch = cue->podPch;
    return 0;
}

__attribute__((section(".text.UpdatePendingFlags_376820")))
void UpdatePendingFlags_376820(SndSlot *slot) {
    if (slot->plChg & SNDSLOT_CHG_VOL) {
        slot->plSteVol = func_003780B0(slot->steVol, slot->fade.cur);
        slot->plSrdVol = func_003780B0(slot->srdVol, slot->fade.cur);
        SdeSsqVregParaChange(slot, 1);
    }
    if (slot->plChg & SNDSLOT_CHG_PAN) {
        SdeSsqVregParaChange(slot, 2);
    }
    if (slot->plChg & SNDSLOT_CHG_PCH) {
        SdeSsqVregParaChange(slot, 4);
    }
    slot->plChg = 0;
}

__attribute__((section(".text.InitRandFields_3768B0")))
void InitRandFields_3768B0(SndSlot *slot, SndCueSlot *cue) {
    SndCueCmd *pc = slot->pc;
    int max;
    cue->podVol = pc->podVol;
    cue->podPan = pc->podPan;
    cue->podPch = pc->podPch;
    max = pc->delayMax;
    if (max == 0) {
        cue->delay = 0;
        return;
    }
    {
        short result;
        if (max < 0x11) {
            result = (short)(SdeRndGet() % (max + 1));
        } else {
            unsigned int x = (unsigned int)SdeRndGet();
            int q = max / 16;
            result = (short)((int)(x % 0x11u) * q);
        }
        cue->delay = result;
    }
}

__attribute__((section(".text.FindSlotEntry_376A10")))
SndSlot *FindSlotEntry_376A10(SndSsqParam *row) {
    SndSlot *slot = &D_00770850[row->slotNo];
    if (slot->state == 0) {
        return slot;
    }
    {
        int prio = row->prioNo;
        int cur = slot->prioNo;
        if (prio < cur) {
            return 0;
        }
        if (prio == cur) {
            if ((row->flags & SNDSE_FLAG_TAKE_SAME) == 0) {
                return 0;
            }
        }
        ClearSlotRefs_376AE0(slot, -1);
        return slot;
    }
}

__attribute__((section(".text.ClearSlotRefs_376AE0")))
void ClearSlotRefs_376AE0(SndSlot *slot, int arg) {
    short a = arg;
    SeqNode *n = D_0076CF20;
    SeqNode *end = D_0076CF20 + 48;
    do {
        if (n->flags != 0) {
            if (n->kind & 0x4) {
                if (n->slotId == slot->id) {
                    func_0037D8B8(n, a);
                }
            }
        }
        n++;
        /* (int): a signed address compare, as retail makes */
    } while ((int)n < (int)end);
    slot->state = 0;
    slot->id = 0;
}
