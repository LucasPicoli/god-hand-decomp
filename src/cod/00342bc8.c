/* cygnus-2.96 matched TU. */

#include "godhand/criSjIf.h"
#include "godhand/globals.h"
#include "godhand/mwsfd.h"

__attribute__((section(".text.mwsfcre_CalcWorkStmBuf")))
void mwsfcre_CalcWorkStmBuf(MwsfdCrePrm *prm, Sint32 *sbuf, Sint32 *abuf,
                            Sint32 *vbuf, Sint32 *wk1, Sint32 *wk2, Sint32 *wk3)
{
    Sint32 nstm;
    Sint32 size;

    nstm = prm->nstm;
    size = prm->size;
    if (nstm <= 0) nstm = 1;
    if (prm->ftype == 2) {
        Sint32 nsct = size / 16384;
        *sbuf = nsct * nstm * 2048;
        *abuf = 0;
        *vbuf = 0;
        *wk1 = 0;
        *wk2 = 0;
        *wk3 = 0;
    } else if (prm->ftype == 3) {
        Sint32 nsct2 = size / 16384;
        *sbuf = nsct2 * nstm * 2048;
        *abuf = 0;
        *vbuf = nsct2 * 1024 + 2048;
        *wk1 = 0;
        *wk2 = 0;
        *wk3 = 0;
    } else {
        Sint32 nsct3 = size / 16384;
        *sbuf = nsct3 * nstm * 2048;
        *abuf = 0;
        *vbuf = nsct3 * 1024 + 2048;
        *wk1 = 24012;
        *wk2 = 24332;
        *wk3 = 33216;
    }
}

/* The bytes the picture buffers need: *frm0 for the decoder's reference pictures, *frm1 for the
 * prm->nfrm frame buffers, each sized as in mwsfcre_MallocTab. Both are 0 when the caller supplied
 * the frame buffers (D_003EC7D0). What *frm0 is for is our guess. */
__attribute__((section(".text.mwsfcre_CalcWorkFrmBuf")))
void mwsfcre_CalcWorkFrmBuf(MwsfdCrePrm *prm, int *frm0, int *frm1)
{
    int w;
    int h;
    int dispW;
    int dispH;
    int nfrm;
    int fmt;
    int bw;
    int bh;
    int size;

    if (D_003EC7D0 != 0) {
        *frm0 = 0;
        *frm1 = 0;
        return;
    }
    nfrm = prm->nfrm;
    mwsfcre_CalcFrmRes(prm, &w, &h, &dispW, &dispH);
    fmt = mwsfcre_ConvBufFmtFromMwsfd(prm->fmt);
    *frm0 = w * h * 9 / 2 + 0x86910;
    bw = w / 16;
    bh = h / 16;
    /* The product is written in both arms, as in mwsfcre_MallocTab: retail copies it for the first
     * (0x342DA4). Held in a local, 63 for 64 instructions. */
    if (fmt == 2)
        size = nfrm * ((bw * bh) * 1024 + 64);
    else
        size = nfrm * ((bw * bh) * 384 + 64);
    *frm1 = size;
}
