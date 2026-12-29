/* SN ProDG ee-gcc 2.95.3 matched TU. */
#include "godhand/SndEntry.h"
#include "godhand/SndSlot.h"
#include "godhand/newlibString.h"
#include "godhand/seqNode.h"
#include "godhand/newlibStdlib.h"

__attribute__((section(".text.StoreSoundEntry_3749D8")))
int StoreSoundEntry_3749D8(short core, SndCore *src) {
    SndCore *dst = &D_0076A7D4[core];
    int n = 0;
    unsigned int used;
    if (core == 0) n = src->unk02 & 1;
    used = src->used;
    if (used >= 0xA) n++;
    if (src->volL >= 0x81) n++;
    if (src->volR >= 0x81) n++;
    if (src->unk08 >= 0x80) n++;
    if (src->unk0A >= 0x80) n++;
    if (((src->effEnd & 0x1FFFF) ^ 0x1FFFF) != 0) n++;
    if (n != 0) return -1;
    dst->used = used;
    dst->unk02 = src->unk02;
    dst->volL = src->volL;
    dst->volR = src->volR;
    dst->unk08 = src->unk08;
    dst->unk0A = src->unk0A;
    dst->effEnd = src->effEnd;
    dst->handle = func_00374AE0((short)used);
    return 0;
}

__attribute__((section(".text.InitSoundBlock_374D98")))
void InitSoundBlock_374D98(short bank, short reqNo, SndSeParam *e)
{
    func_003A52F0(e, 0, sizeof(SndSeParam));
    e->reqNo = reqNo;
    e->bank = bank;
    e->flags = SNDSE_FLAG_DUMMY;
}

__attribute__((section(".text.BuildSoundNode_374DF8")))
int BuildSoundNode_374DF8(SndSeParam *e, int id) {
    SeqCmd *c;
    if (e->flags & SNDSE_FLAG_DUMMY) return 0;
    c = func_0037D170();
    if (c == 0) return 0;
    c->used = 3;
    if (id != 0) c->owner = id;
    else c->owner = SdeSndIdNew();
    c->flags = 2;
    c->mask = 1;
    c->slotId = 0;
    c->all = -1;
    c->link = -1;
    c->arg = 0;
    c->trkId = 0;
    c->plBitFlag = 0;
    c->plSteVol = 0;
    c->plSrdVol = 0;
    c->plStePan = 0;
    c->plDopPch = 0;
    memcpy(&c->tbl, e, sizeof(SndSeParam));
    if (c->tbl.bankEnt != SNDSE_NO_BANK_ENT) {
        c->mask |= SEQCMD_M_SEQUENCE;
    }
    return c->owner;
}

__attribute__((section(".text.AddSoundEntry_374F30")))
int AddSoundEntry_374F30(int id, SndSeParam *e) {
    SeqCmd *c = func_0037D170();
    if (c == 0) return -1;
    c->used = 1;
    c->mask = 1;
    c->all = 1;
    c->owner = id;
    c->flags = SEQCMD_F_STOP;
    c->link = -1;
    c->slotId = 0;
    c->arg = 0;
    c->trkId = 0;
    c->plBitFlag = 0;
    c->plSteVol = 0;
    c->plSrdVol = 0;
    c->plStePan = 0;
    c->plDopPch = 0;
    memcpy(&c->tbl, e, sizeof(SndSeParam));
    if (D_00773250[c->tbl.bank] != 0 && c->tbl.bankEnt != SNDSE_NO_BANK_ENT) {
        c->mask |= SEQCMD_M_SEQUENCE;
    }
    return 0;
}

__attribute__((section(".text.SdeIssStatusGetBySndId")))
int SdeIssStatusGetBySndId(int id) {
    if (SeqCmd_findStartByMask(1, id) != 0) return 1;
    if (func_0037D060(id) != 0) return 2;
    return 0;
}

__attribute__((section(".text.func_00375128")))
int func_00375128(short bank) {
    if (func_0037D220(1, bank) != 0) return 1;
    if (func_0037D100(bank & 0xFFFF) != 0) return 2;
    return 0;
}

__attribute__((section(".text.UpdateEntryVolume_3751B8")))
int UpdateEntryVolume_3751B8(SndSeParam *e, short dist) {
    short v;
    int d = dist;
    SndBank *bank = &D_0076DF10[e->bank];
    int r;
    if (bank->tbl != 0 && (e->flags & 1) == 0) {
        r = func_003781F8(d, e, &v);
        if (r == -1) return -1;
        if (r == 0) {
            int vol = e->steVol * v / SNDSE_VOL_MAX;
            e->steVol = vol;
            e->srdVol = vol;
        }
        r = func_00378398(d, e, &v);
        if (r == -1) return -1;
        if (r == 0) {
            e->dopPch = v;
        }
    }
    return 0;
}

__attribute__((section(".text.UpdateEntryParams_3752A0")))
int UpdateEntryParams_3752A0(SndSeParam *e, int dir) {
    int r = 0;
    short d = (short)dir;
    short pan;
    if ((e->flags & SNDSE_FLAG_PAN_FIX) == 0) {
        r = func_00378180(d, &pan);
        if (r == 0) {
            e->stePan = pan;
        }
    }
    if ((e->flags & 4) == 0) {
        e->srdDir = d;
    }
    return r;
}

__attribute__((section(".text.InitSoundEntry_375B90")))
void InitSoundEntry_375B90(short blkNo, short reqNo, SndSsqParam *e)
{
    func_003A52F0(e, 0, sizeof(SndSsqParam));
    e->reqNo = reqNo;
    e->blkNo = blkNo;
    e->flags = SNDSE_FLAG_DUMMY;
}

__attribute__((section(".text.BuildSoundEvent_375BF0")))
int BuildSoundEvent_375BF0(SndSsqParam *e)
{
    SndVoice *v;
    if (e->flags & SNDSE_FLAG_DUMMY) {
        return 0;
    }
    v = func_00376978();
    if (v == 0) {
        return 0;
    }
    v->active = 1;
    v->id = SdeSndIdNew();
    v->flags = e->useType;
    v->unk09 = 4;
    v->cmd = -1;
    v->tbl = *e;
    return v->id;
}

__attribute__((section(".text.BuildSoundEventCd0_375CD0")))
int BuildSoundEventCd0_375CD0(int id, SndSsqParam *e)
{
    SndVoice *v;
    v = func_00376978();
    if (v == 0) {
        return -1;
    }
    v->flags = SND_VOICE_FLAG_SKIP;
    v->id = id;
    v->unk09 = 4;
    v->active = 1;
    v->cmd = 1;
    v->tbl = *e;
    return 0;
}

__attribute__((section(".text.ForwardSoundEventAll_375DE0")))
int ForwardSoundEventAll_375DE0(short vol, short count)
{
    SndSlot *slot = D_00770850;
    SndSlot *end = D_00770850 + SND_SLOT_NUM;
    do {
        if (slot->state != 0) {
            if (BuildSoundEventEntry_375E78(slot->id, vol, count) == -1) {
                return -1;
            }
        }
        slot++;
        /* (int): a signed address compare, as retail makes */
    } while ((int)slot < (int)end);
    return 0;
}

__attribute__((section(".text.BuildSoundEventEntry_375E78")))
int BuildSoundEventEntry_375E78(int id, short vol, short count)
{
    SndVoice *v;
    v = func_00376978();
    if (v == 0) {
        return -1;
    }
    v->active = 1;
    v->tbl.fade.count = count;
    v->id = id;
    v->flags = SND_VOICE_FLAG_SKIP;
    v->unk09 = 4;
    v->tbl.fade.target = vol;
    v->cmd = 0;
    return 0;
}
