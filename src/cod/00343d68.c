/* cygnus-2.96: MWSFCRE_ResetSfdHn, starts playback of the attached movie handle
 * with func_00345848 as its callback; reports and returns -1 on failure. */
#include "godhand/globals.h"
#include "godhand/mwsfd.h"
extern int SFD_Stop(SftimHn *hn);
extern int SFD_SetErrFn(SftimHn *hn, void (*fn)(void *obj, int code), void *obj);
extern void func_00345848(void *mw, int code);
extern int mwsfcre_AttachPicUsrBuf(MwsfdHn *mw);

__attribute__((section(".text.MWSFCRE_ResetSfdHn")))
int MWSFCRE_ResetSfdHn(MwsfdHn *mw)
{
    SftimHn *sfd = mw->sfd;
    mw->sfd = 0;
    if (SFD_Stop(sfd) != 0) {
        MWSFSVM_Error(D_004573D8);
        return -1;
    }
    mw->sfd = sfd;
    if (SFD_SetErrFn(sfd, func_00345848, mw) != 0) {
        MWSFLIB_SetErrCode(-0x12F);
        MWSFSVM_Error(D_00457410);
        return -1;
    }
    mwsfcre_AttachPicUsrBuf(mw);
    return 0;
}
