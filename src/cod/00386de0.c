/* sn-2.95.3-136 matched TU. */
#include "godhand/sndBank.h"

/* Copy row reqNo of stream bank blkNo to row, then its file's tag from trkMax to loopEndAdrs
 * (0x386EF4-0x386F24). When the bank has no such row or the row holds no sound, row is cleared and
 * turned off; returns -1. */
__attribute__((section(".text.SdeStrTblGet")))
int SdeStrTblGet(short blkNo, short reqNo, SndStrRow *row)
{
    SndStrBank *bank;
    SndStrRow *src;
    SndStrTag *tag;

    bank = &D_0076E510[blkNo];
    /* (short): retail loads the low half of the count (lh, 0x386E08); 1 word differs (of 86)
     * without it */
    if (reqNo >= (short)bank->strNum) {
        strTblSetError(blkNo, reqNo, row);
        return -1;
    }
    /* in two statements: 85 for 86 instructions as &bank->str[reqNo] */
    src = bank->str;
    src += reqNo;
    if (src->bitFlag & SNDSTR_ROW_OFF) {
        strTblSetError(blkNo, reqNo, row);
        return -1;
    }
    *row = *src;
    tag = &bank->tag[row->strNo];
    row->trkMax = tag->trkMax;
    row->smpRate = tag->smpRate;
    row->fileOfst = tag->fileOfst;
    row->fileSize = tag->fileSize;
    row->loopTopAdrs = tag->loopTopAdrs;
    row->loopEndAdrs = tag->loopEndAdrs;
    row->blkNo = blkNo;
    row->reqNo = reqNo;
    return 0;
}
