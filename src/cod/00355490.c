/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

__attribute__((section(".text.SFMPVF_SearchVfrmData")))
SfdVfrm *SFMPVF_SearchVfrmData(SftimHn *hn, SfdFrm *frm)
{
    SfdWork *w = hn->mpv.work;
    SfdFrm *e;
    int i;

    for (i = 0, e = w->frm; i < w->nfrm; i++, e++) {
        if (e == frm) {
            return &hn->vfrm[i];
        }
    }
    return 0;
}
