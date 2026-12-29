/* cygnus-2.96: create the MPV decoder for a Sofdec handle: set it up with its header callback, picture
 * sizes and mode, and attach the work buffer when one is configured. */
#include "godhand/sftim.h"
#include "godhand/MpvHandle.h"
#include "godhand/globals.h"
extern void func_003563B8(SftimHn *hn);
extern MpvHandle *MPV_Create(void);
extern int MPV_SetErrFunc(MpvHandle *mpv, int (*cb)(int a0, int a1), SftimHn *hn);
extern int func_00354D68(MpvHandle *mpv);
extern int MPV_SetCond(MpvHandle *mpv, int id, int val);
extern int ReturnK_003EE2BC_00358A38_358A38(void);
extern int sfmpv_ErrFn(int a0, int a1);

__attribute__((section(".text.SFMPV_Create")))
int SFMPV_Create(SftimHn *hn)
{
    SfdWork *w = &hn->wk;
    int r;
    MpvHandle *mpv;

    r = GetArrayElemA0C_35A1C8(hn, 5);
    if (r == 0)
        return r;
    hn->mpv.work = w;
    r = sfmpv_InitInf(hn, w);
    if (r != 0)
        return r;
    func_003563B8(hn);
    mpv = MPV_Create();
    if (mpv == 0)
        return SFLIB_SetErr(0, 0xFF000F0A);
    if (MPV_SetErrFunc(mpv, sfmpv_ErrFn, hn) != 0) {
        func_00354D68(mpv);
        return SFLIB_SetErr(0, 0xFF000F0B);
    }
    MPV_SetCond(mpv, 1, GetArrayElemA0C_35A1C8(hn, 0));
    MPV_SetCond(mpv, 2, GetArrayElemA0C_35A1C8(hn, 1));
    MPV_SetCond(mpv, 6, hn->prm.fmt);
    w->dec = mpv;
    if (ReturnK_003EE2BC_00358A38_358A38() != 0)
        /* (unsigned char *): the global holds the area's address */
        func_00350528(hn, (unsigned char *)D_00766C18, D_00766C1C, D_00766C20);
    return 0;
}
