/* sn-2.95.3-136 matched TU. */
#include "godhand/SndSlot.h"
#include "godhand/seqNode.h"
#include "godhand/sndBank.h"

/* Queues a voice request for cue, from its row of the slot's bank, and copies the slot's play
 * parameters into it. Nothing is queued when the row is marked SNDSE_FLAG_DUMMY (0x376BD4) or no
 * request is free (0x376BEC). */
__attribute__((section(".text.func_00376B80")))
void func_00376B80(SndSlot *slot, SndCueSlot *cue)
{
    SndSeParam *row;
    SeqCmd *c;
    int flags;

    /* (SndSeParam *): data is a char *, and this bank's rows are SndSeParams (0x376BC0). Two
     * statements: retail loads data and adds the row to the same register (0x376BC8, 0x376BCC). */
    row = (SndSeParam *)D_0076EA50[slot->blkNo].data;
    row += cue->reqNo;
    if (row->flags & SNDSE_FLAG_DUMMY)
        return;
    c = func_0037D170();
    if (c == 0)
        return;
    c->used = 3;
    /* A local: retail sets it here (0x376C0C) and keeps it over SdeSsqVexeComParaSet until the
     * store of tbl.flags (0x376C84). */
    flags = SNDSE_FLAG_PRIO_F | SNDSE_FLAG_PAN_FIX | 5;
    c->owner = cue->sndId;
    c->slotId = slot->id;
    c->flags = slot->useType;
    c->mask = 4;
    c->all = -1;
    c->arg = 0;
    c->link = slot->workId;
    c->trkId = cue->workId;
    SdeSsqVexeComParaSet(slot, c);
    c->tbl.bank = cue->blkNo;
    c->tbl.reqNo = cue->reqNo;
    c->tbl.smpNo = row->smpNo;
    c->tbl.chNo = slot->chNo + cue->workId;
    c->tbl.poly = 0;
    c->tbl.prioNo = 0x7F;
    c->tbl.srdType = 0;
    c->tbl.paraChg = 0;
    c->tbl.efx = slot->funcBit;
    c->tbl.flags = flags;
    c->tbl.steVol = cue->podVol;
    c->tbl.srdVol = cue->podVol;
    c->tbl.stePan = cue->podPan;
    c->tbl.srdDir = 0;
    c->tbl.rndPchL = row->rndPchL;
    c->tbl.rndPchH = row->rndPchH;
    c->tbl.dopPch = cue->podPch;
    c->tbl.tblIdx = SNDSE_TBL_FIX;
    c->tbl.free[0] = c->tbl.free[1] = 0;
    c->tbl.free[2] = c->tbl.free[3] = 0;
}
