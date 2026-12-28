/* cygnus-2.96: work out how many ADX blocks to decode this pass and dispatch to the stereo, extended
 * or mono expander. */
#include "godhand/adxbObj.h"

__attribute__((section(".text.ADXB_EvokeDecode")))
void ADXB_EvokeDecode(ADX_BASIC *b)
{
    AdxDecPara *in = &b->dp;
    int nch = in->nch;
    int blk, end, pos, wpos, room;
    int full, len;
    int nin, nout, nend, nroom, tail;

    nin = in->niblk / nch;
    end = in->pcmbsize;
    pos = in->wpos;
    blk = in->blknsmpl;
    wpos = in->lp_nsmpl;
    nend = (end - pos + blk - 1) / blk;
    nout = (wpos + blk - 1) / blk;
    room = in->nroom;
    tail = blk - (wpos + blk - 1) % blk - 1;
    full = wpos < room;
    len = nend * blk;
    if (nout < nend)
        nend += pos + len - tail < end;
    room += full * tail;
    nroom = room / blk;
    if (nroom < nin)
        nin = nroom;
    if (nout < nin)
        nin = nout;
    if (nend < nin)
        nin = nend;
    if (nch == 2) {
        ADXB_EvokeExpandSte(b, nin);
        return;
    }
    if (b->pl2enc != 0) {
        ADXB_EvokeExpandPl2(b, nin);
        return;
    }
    ADXB_EvokeExpandMono(b, nin);
}
