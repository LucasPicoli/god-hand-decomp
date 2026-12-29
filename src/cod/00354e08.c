/* cygnus-2.96: SFMPV_GetRead, takes the next picture, puts its info in *out and records its time;
 * in mode 2 also gives it an id. */
#include "godhand/sftim.h"

__attribute__((section(".text.SFMPV_GetRead")))
int SFMPV_GetRead(SftimHn *hn, SfdFrmInf **out, int *frmId)
{
    SftimWork *tim = &hn->tim;
    SfdFrm *frm;
    SfdFrmInf *inf;
    int ok;

    frm = SFMPVF_HoldFrm(hn);
    if (frm == 0) {
        *out = 0;
        return (int)frm;
    }
    sfmpv_SetFrmInf(hn, frm, out);
    inf = *out;
    tim->frmTime = inf->time;
    tim->frmUnit = inf->unit;
    ok = SFTIM_IsGetFrmTime(hn, inf);
    if (ok == 0) {
        *out = 0;
        return ok;
    }
    if (hn->frmMode == 2) {
        int id = SFMPVF_IssueFrmId(hn);
        frm->id = id;
        *frmId = id;
    }
    return 0;
}
