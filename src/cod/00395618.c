/* ee-2.9-991111 matched TU. */

/* ee-2.9-991111 */

#include <godhand/sync.h>
#include "godhand/gsStoreImage.h"

__attribute__((section(".text.sceGsSetDefStoreImage")))
int sceGsSetDefStoreImage(sceGsStoreImage *sg, short sbp, short sbw, short spsm,
                  short ssax, short ssay, short rrw, short rrh)
{
    sg->vifcode[0] = 0;
    sg->vifcode[1] = 0x06008000;
    sg->vifcode[2] = 0x13000000;
    sg->vifcode[3] = 0x50000006;
    *(u_long128 *)&sg->giftag = 0;
    sg->giftag.NLOOP = 5;
    sg->giftag.EOP   = 1;
    sg->giftag.NREG  = 1;
    sg->giftag.REGS0 = 0xE;
    sg->bitbltbuf     = SCE_GS_SET_BITBLTBUF(sbp, sbw, spsm, 0, 0, 0);
    sg->bitbltbufaddr = SCE_GS_BITBLTBUF;
    sg->trxpos        = SCE_GS_SET_TRXPOS(ssax, ssay, 0, 0, 0);
    sg->trxposaddr    = SCE_GS_TRXPOS;
    sg->trxreg        = SCE_GS_SET_TRXREG(rrw, rrh);
    sg->trxregaddr    = SCE_GS_TRXREG;
    sg->finish        = 0;
    sg->finishaddr    = SCE_GS_FINISH;
    sg->trxdir        = 1;
    sg->trxdiraddr    = SCE_GS_TRXDIR;
    GH_SYNC();
    return 7;
}
