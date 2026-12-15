/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/mwsfd.h"

extern void *D_00758A38[];

/* Size one frame buffer from prm's 16x16 blocks (1024 bytes a block in format
 * 2, else 384, + 64), then take prm->nfrm of them: from D_00758A38 when D_003EC7D0
 * is set (-1 when it holds fewer than nfrm + 2 or D_003EC7D4 is too small),
 * otherwise from func_00344568. -1 when any buffer is 0. */
__attribute__((section(".text.mwsfcre_MallocTab")))
int mwsfcre_MallocTab(MwsfdHn *hn, MwsfdCrePrm *prm, void **tab)
{
    int w;
    int h;
    int nfrm;
    int fmt;
    int bw;
    int bh;
    int sz;
    int i;
    int ret;

    ret = 0;
    w = prm->w;
    h = prm->h;
    nfrm = prm->nfrm;
    fmt = mwsfcre_ConvBufFmtFromMwsfd(prm->fmt);
    /* bw and bh: dividing inside each product comes out 8 instructions long */
    bw = w / 16;
    bh = h / 16;
    if (fmt == 2) {
        sz = (bw * bh) * 1024 + 64;
    } else {
        sz = (bw * bh) * 384 + 64;
    }
    if (D_003EC7D0 != 0) {
        if (D_003EC7D0 < nfrm + 2 || D_003EC7D4 < sz) {
            ret = -1;
        } else {
            for (i = 0; i < nfrm; i++) {
                tab[i] = D_00758A38[i];
                if (tab[i] == 0) {
                    ret = -1;
                }
            }
        }
    } else {
        for (i = 0; i < nfrm; i++) {
            tab[i] = func_00344568(hn, sz);
            if (tab[i] == 0) {
                ret = -1;
            }
        }
    }
    return ret;
}
