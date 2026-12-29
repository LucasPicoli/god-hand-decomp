/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

/* The picture whose info inf is, or 0. */
__attribute__((section(".text.SFMPVF_SearchFrmObj")))
SfdFrm *SFMPVF_SearchFrmObj(SftimHn *hn, SfdFrmInf *inf)
{
    SfdFrm *frm;
    SfdVfrm *vf;
    int i;

    vf = hn->vfrm;
    frm = hn->mpv.work->frm;
    for (i = 0; i < SFD_FRM_NUM; i++) {
        if (&vf->inf == inf)
            return frm;
        vf++;
        frm++;
    }
    return 0;
}
