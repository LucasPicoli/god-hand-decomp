/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

__attribute__((section(".text.sfmpv_AddReadSub")))
int sfmpv_AddReadSub(SftimHn *hn, SfdFrmInf *inf, int id)
{
    SfdWork *w = hn->mpv.work;
    SfdFrm *frm;
    SfdVfrm *vf;

    if (hn->frmMode == 2) {
        frm = SFMPVF_SearchFrmObjFromId(hn, id);
        if (frm == 0) {
            return SFLIB_SetErr(hn, 0xFF000F1F);
        }
        vf = SFMPVF_SearchVfrmData(hn, frm);
    } else {
        vf = func_00355258(hn, inf);
        if (vf->used != 1) {
            return SFLIB_SetErr(hn, 0xFF000F0E);
        }
        frm = SFMPVF_SearchFrmObj(hn, inf);
        if (w->drawn != frm) {
            return SFLIB_SetErr(hn, 0xFF000F0F);
        }
    }
    vf->used = 0;
    SFMPVF_EndDrawFrm(frm);
    return 0;
}
