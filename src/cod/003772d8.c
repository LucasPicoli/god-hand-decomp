/* sn-2.95.3-136: rexeCmdExec, applies a channel command (copy params, update, key-off) to its 0xA0 channel. */
#include "godhand/seqNode.h"
#include "godhand/SndReq.h"
extern void CopyChannelParams_377378(SndCh *ch, SndReq *c);
extern void cmdParaChg_377428(SndCh *ch, SndReq *c);

__attribute__((section(".text.rexeCmdExec")))
int rexeCmdExec(SndReq *c)
{
    SndCh *ch = &D_0076E910[c->workId];

    if (ch->flags == 0)
        return -1;
    switch (c->cmd) {
    case 0:
        CopyChannelParams_377378(ch, c);
        break;
    case 1:
        cmdParaChg_377428(ch, c);
        break;
    case 2:
        ch->unk16 = 1;
        break;
    }
    return 0;
}
