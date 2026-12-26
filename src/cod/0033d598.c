/* cygnus-2.96 matched TU. */
#include "godhand/adxbObj.h"

/* After a decode pass: count the samples the blocks produced (the last block
 * only up to the end of the data), and when the write position runs past the
 * output ring, copy the overhang back to its start. */
__attribute__((section(".text.ADXB_EndDecode")))
void ADXB_EndDecode(ADX_BASIC *adx)
{
    AdxDecPara *work;
    int frameLen;
    int nblk;
    int rest;
    int ringDist;
    int ringLen;
    short *obuf;
    int perFrame;
    int wpos;
    int ndec;
    int nch;
    int last;
    int len;
    int pad;

    work = &adx->dp;
    frameLen = work->blknsmpl;
    last = work->lp_nsmpl + frameLen - 1;
    ringLen = adx->pcmbsize;
    nblk = last / frameLen;
    rest = last % frameLen;
    pad = frameLen - rest - 1;
    obuf = work->pcmbuf;
    ringDist = adx->pcmbdist;
    perFrame = work->blksize;
    wpos = work->wpos;
    ndec = Obj33F8_GetWord_10_FB60(adx->xpd);
    nch = work->nch;
    len = ndec * frameLen / nch;
    adx->ndeclen = ndec * perFrame;
    if (ndec >= nblk * nch) {
        len -= pad;
    }
    adx->ndecsmpl = len;
    wpos += len;
    if (wpos >= ringLen) {
        wpos -= ringLen;
        if (work->nch == 2 || adx->pl2enc != 0) {
            ADXB_CopyExtraBufSte(obuf, ringLen, ringDist, wpos);
        } else {
            ADXB_CopyExtraBufMono(obuf, ringLen, ringDist, wpos);
        }
    }
}
