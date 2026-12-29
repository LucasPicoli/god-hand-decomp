/* cygnus-2.96: destroy the MPV decoder of a handle, keeping its parameters for the next one. */
#include "godhand/sftim.h"
#include "godhand/globals.h"
extern void SFMPVP_Destroy(SftimHn *hn);
extern int func_00354D68(struct MpvHandle *mpv);

__attribute__((section(".text.SFMPV_Destroy")))
int SFMPV_Destroy(SftimHn *hn)
{
    SfdWork *w = hn->mpv.work;
    struct MpvHandle *mpv = w->dec;

    if (mpv == 0)
        return 0;
    D_00766BA8 = w->cfg;
    D_00766BD0 = w->mpegBuf;
    D_00766BD8 = w->frmBuf;
    /* (int): the global holds the address as an int */
    D_00766C18 = (int)w->usrRec.base;
    D_00766C1C = w->usrRec.num;
    D_00766C20 = w->usrRec.size;
    SFMPVP_Destroy(hn);
    if (func_00354D68(mpv))
        return SFLIB_SetErr(hn, 0xFF000F0C);
    w->dec = 0;
    return 0;
}
