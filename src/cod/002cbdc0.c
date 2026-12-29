/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/SndReq.h"
#include "godhand/seqNode.h"
#include "godhand/sndTiming.h"


/* Pushes a call onto the recent-call ring. */
__attribute__((section(".text.cSnd_SeRecentPush")))
void cSnd_SeRecentPush(cSnd *self, int a, int b, int key)
{
    int pos;
    pos = self->recentPos + 1;
    pos %= CSND_SE_RECENT_NUM;
    self->recentPos = pos;
    self->recent[pos].a = a;
    self->recent[self->recentPos].b = b;
    self->recent[self->recentPos].key = key;
}

/* compiler: sn-2.95.3-136 ; extra keys: none */

__attribute__((section(".text.SdeSystemEfxGet")))
void SdeSystemEfxGet(short i, SndCore *dst) {
    *dst = D_0076A7D4[i];
}

/* compiler: sn-2.95.3-136 ; extra keys: none */


__attribute__((section(".text.SdePlayVolReset")))
void SdePlayVolReset(unsigned char f) {
    SndTiming *sys;
    sys = &D_0076A790;
    if (f & 1)
        sys->lumpFlag |= 1;
    if (f & 2)
        sys->lumpFlag |= 4;
    if (f & 4)
        sys->lumpFlag |= SNDSYS_LUMP_KIND4_MODE1;
}

/* compiler: sn-2.95.3-136 ; extra keys: none */


__attribute__((section(".text.SdeStrExeSearchByWorkId")))
SndReq *SdeStrExeSearchByWorkId(short workId) {
    SndReq *p;
    SndReq *end;
    p = D_0076E590;
    end = D_0076E590 + SNDREQ_NUM;
    do {
        if (p->used != 0 && (p->flags & SNDREQ_F_COMMAND) == 0 &&
            p->workId == workId)
            return p;
        p++;
        /* (int): a signed address compare, as retail makes */
    } while ((int)p < (int)end);
    return 0;
}

/* compiler: sn-2.95.3-136 ; extra keys: none */
__attribute__((section(".text.func_0037C160")))
void func_0037C160(SeqLink *link, SeqCmd *c) {
    link->flags = c->used;
    link->cmdFlags = c->flags;
    link->kind = c->mask;
    link->age = 0;
    link->owner = c->owner;
    link->slotId = c->slotId;
    link->link = c->link;
    link->bank = c->tbl.bank;
    link->reqNo = c->tbl.reqNo;
    link->prio = c->tbl.prioNo;
    link->bankEnt = c->tbl.bankEnt;
}

/* compiler: sn-2.95.3-136 ; extra keys: none */
__attribute__((section(".text.func_003810F8")))
void func_003810F8(char *a0, char *a1) {
    int v;
    unsigned int w;
    if (*(int *)(a1 + 0x38) & 0x8000) {
        v = *(unsigned char *)(a0 + 5);
        *(unsigned char *)(a0 + 5) = (v == 0) ? 9 : v - 1;
    }
    if (*(int *)(a1 + 0x38) & 0x2000) {
        w = *(unsigned char *)(a0 + 5);
        if (w < 9) *(unsigned char *)(a0 + 5) = w + 1;
        else *(unsigned char *)(a0 + 5) = 0;
    }
}
