/* sn-2.95.3-136 matched TU. */
#include "godhand/gameWork.h"
#include "godhand/drawQueue.h"
#include "godhand/gsLoadImage.h"
#include "godhand/texBank.h"

/* Append a CLUT or image upload from blk to the packet list and queue it.
 * mode 0 adds dbp to the copied TBP; mode 1 writes dbp | 0x10000. */
__attribute__((section(".text.ImageUpList_addBlock")))
int ImageUpList_addBlock(ImageUpList *list, TexUpBlock *blk, int dbp, int mode, int kind)
{
    int n;
    ImageUpPkt *p;
    TexUpRegs *s;

    if (mode >= 0 && (D_00747A2C.unk00 & SYS_NO_IMAGEUP))
        return -1;
    n = list->num;
    if (n == IMAGEUP_MAX)
        return -1;
    p = &list->slot[n][D_007476B0 & 1];
    list->num = n + 1;
    /* (TexUpRegs *): blk->data is the block's prebuilt GS register set-up */
    s = (TexUpRegs *)blk->data;
    /* The tag is written first here; retail stores the VIF word (0x150E5C), then the tag
     * (0x150E74). With vif first, 107 for 104 instructions. */
    p->tag0 = ((unsigned long)((unsigned int)&p->dataTag & 0x0FFFFFFF) << 32) | 0x20000005;
    p->vif = 0x50000005;
    p->u.qw[1] = s->qw[1];
    /* xori 1 / andi 1 at 0x150E64. mode != 1 is 103 for 104. */
    if ((mode ^ 1) & 1)
        p->u.r.bitbltbufDst += dbp;
    else
        p->u.r.bitbltbufDst = dbp | 0x10000;
    p->u.qw[3] = s->qw[3];
    /* imageTagLo is read twice (0x150EBC, 0x150ED8). One local is 101 for 104. */
    /* (unsigned int), (unsigned long): the DMA tag holds the address as 28 bits from bit 32 */
    p->dataTag = (unsigned long)(unsigned int)(((s->r.imageTagLo & 0x7FFF) + 1) | 0x30000000)
        | ((unsigned long)((unsigned int)&s->r.imageTagLo & 0x0FFFFFFF) << 32);
    p->endTag = ((s->r.imageTagLo & 0x7FFF) + 1) | 0x50000000;
    if (kind == 0 || kind == 3)
        func_0031A650(D_00754C80, 1, 0xE, p, p->unk80);
    else if (kind == 2)
        func_0031A650(D_00754C80, 6, 8, p, p->unk80);
    else if (kind == 1)
        func_0031A650(D_00754C80, 1, 2, p, p->unk80);
    return 0;
}
