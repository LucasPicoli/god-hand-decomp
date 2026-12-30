/* sn-2.95.3-136 matched TU. */
#include "godhand/seqNode.h"
#include "godhand/SndReq.h"

/* sn-2.95.3-136 candidate. */

__attribute__((section(".text.rexeCtlOpen")))
int rexeCtlOpen(SndReq *r)
{
    SndCh *c;
    unsigned int i;

    c = &D_0076E910[r->workId];
    if (c->flags != 0)
        return -1;
    c->flags = 1;
    c->handle = r->handle;
    c->unk08 = r->u.start.unk00;
    c->unk0A = r->u.start.unk02;
    c->unk0C = r->u.start.unk04;
    c->prio = r->flags;
    c->unk0F = 2;
    c->unk10 = 0;
    c->unk12 = r->u.start.unk0C;
    c->kind = 0;
    c->unk16 = 0;
    c->steVol = r->u.start.steVol;
    c->srdVol = r->u.start.srdVol;
    for (i = 0; i < 4; i++) {
        if (i <= (r->u.start.voiceNum - 1) / 2)
            c->trk[i].vol = r->u.start.vol[i][0];
        else
            c->trk[i].vol = 0;
        c->trk[i].unk2 = 0;
        c->trk[i].unk4 = 0;
        c->trk[i].unk6 = 0;
        c->tblA[i] = func_003780B0(c->steVol, c->trk[i].vol);
        c->tblB[i] = func_003780B0(c->srdVol, c->trk[i].vol);
    }
    c->unk58 = r->u.start.unk30;
    c->tblC[0] = r->u.start.tblC[0];
    c->tblC[1] = r->u.start.tblC[1];
    c->tblC[2] = 0;
    c->tblC[3] = 0;
    c->voiceNum = r->u.start.voiceNum;
    c->unk7C[0] = r->u.start.unk44[0];
    c->unk7C[1] = r->u.start.unk44[1];
    c->unk7C[2] = r->u.start.unk44[2];
    c->unk7C[3] = r->u.start.unk44[3];
    c->unk7C[4] = r->u.start.unk44[4];
    for (i = 0; i < 8; i++)
        c->slot[i] = 0;
    for (i = 0; i < c->voiceNum; i++)
        SndMsg_buildVoiceNode(c, &r->u.start, i);
    return 0;
}
