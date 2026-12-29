/* sn-2.95.3-136 matched TU. */

#include "godhand/adxPly.h"
#include "godhand/cSnd.h"
#include "godhand/menuCtl.h"
#include "godhand/cObjPtrArrayWrapper.h"
#include "godhand/SndSlot.h"
#include "godhand/sync.h"
#include "godhand/globals.h"

/* Once the current slot's stream header is in, read its format into the slot info and rebuild the page. */
__attribute__((section(".text.MenuCtl_readSlotStreamInfo")))
void MenuCtl_readSlotStreamInfo(MenuCtl *ctl)
{
    MenuSlot *slot = &ctl->slot[ctl->slotNo];
    MenuInfo *info = &slot->info;

    if (GuardedCall_00329FD0_329F98((AdxPly *)info->handle) < 2) {
        return;
    }
    info->f00 = func_0032A4A8(info->handle);
    info->f04 = func_0032A530(info->handle);
    info->f08 = func_0032A5B8((AdxPly *)info->handle);
    info->f0C = func_0032A648(info->handle);
    func_00380EB0(ctl, info, (MenuList *)slot);
    ctl->state = 1;
}

/* Append value when the wrapper's length is still below its capacity; return the new element, or 0 when full. */
__attribute__((section(".text.cObjPtrArrayWrapper_pushBack")))
void **cObjPtrArrayWrapper_pushBack(PtrVecRef *self, void *value)
{
    void *local;
    PtrVec *v;
    void **vp;

    local = value;
    if (!PtrVecRef_hasRoom(self))
        return 0;
    vp = &local;
    v = self->v;
    if (v->end != v->cap) {
        if (v->end != 0)
            *v->end = local;
        v->end = v->end + 1;
    } else {
        PtrVec_insertAux(v, v->end, vp);
    }
    return self->v->end - 1;
}

/* Start a sound slot from a descriptor: claim a slot, copy the descriptor, derive the two channel gains and load the script cursor from the bank; -1 when no slot is free. */
__attribute__((section(".text.SndSlot_startFromDesc")))
int SndSlot_startFromDesc(SndVoice *v)
{
    SndSlot *s;
    char *base;
    int *tbl;
    unsigned short vol;
    unsigned short ste;
    SndCueCmd *p;

    s = FindSlotEntry_376A10(&v->tbl);
    if (s == 0)
        return SND_SLOT_FULL;
    s->state = 1;
    s->id = v->id;
    s->blkNo = v->tbl.blkNo;
    s->reqNo = v->tbl.reqNo;
    s->smpNo = v->tbl.smpNo;
    s->useType = v->tbl.useType;
    s->chNo = v->tbl.chNo;
    s->prioNo = v->tbl.prioNo;
    s->plChg = 0;
    s->funcBit = v->tbl.efx;
    s->bitFlag = v->tbl.flags;
    vol = v->tbl.fade.cur;
    s->fade.cur = vol;
    s->fade.target = 0;
    s->fade.step = 0;
    s->fade.count = 0;
    ste = v->tbl.steVol;
    s->steVol = ste;
    s->srdVol = v->tbl.srdVol;
    s->plSteVol = func_003780B0(ste, vol);
    s->plSrdVol = func_003780B0(s->srdVol, s->fade.cur);
    s->stePan = v->tbl.stePan;
    s->dopPch = v->tbl.dopPch;
    base = D_0076EA50[s->blkNo].tbl3;
    /* int arithmetic: with a pointer operand gcc normalises the addu operand order, retail has index first */
    tbl = (int *)(((int)s->smpNo << 2) + (int)base);
    p = (SndCueCmd *)(base + *tbl); /* a script, at its offset in tbl3 */
    s->seq = p;
    s->pc = p;
    s->seqEnd = p;
    s->wait = p->wait;
    s->kind = p->kind;
    s->sub = p->sub;
    ctlTrkInit(s);
    return 0;
}

#define EE_INTC_MASK  ((volatile unsigned int *)0x10000010)
#define INTC_VBLANK_START_MASK  0x400   /* VBLANK start enable bit of the INTC mask */

/* Count the call, flush the sound state when the mode word is 1, then unmask the INTC bit and enable interrupts; returns 0. */
__attribute__((section(".text.IntrCtl_enableVblankStart")))
int IntrCtl_enableVblankStart(void)
{
    D_00753D88++;
    if ((D_00747A18 ^ 1) == 0)
        func_002CA690(&D_005FEE00);
    *EE_INTC_MASK |= INTC_VBLANK_START_MASK;
    GH_SYNC();
    GH_EI();
    return 0;
}
