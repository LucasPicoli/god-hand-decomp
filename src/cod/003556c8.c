/* cygnus-2.96: SFMPVF_HoldFrm, under the lock, picks the best unattached picture in state 2 or 4
 * according to sfmpvf_IsChkFirst. */
#include "godhand/sftim.h"

__attribute__((section(".text.SFMPVF_HoldFrm")))
SfdFrm *SFMPVF_HoldFrm(SftimHn *hn)
{
    char guard[16];
    SfdFrm *best = 0;
    SfdFrm *frm;
    SfdWork *w;
    int i, n;

    Thunk_func_0033B658(guard);
    w = hn->mpv.work;
    n = w->nfrm;
    frm = w->frm;
    for (i = 0; i < n; i++, frm++) {
        if ((frm->h.state == 2 || frm->h.state == 4) && frm->id == -1) {
            if (sfmpvf_IsChkFirst(best, frm) != 0)
                best = frm;
        }
    }
    Thunk_func_0033B670(guard);
    return best;
}
