/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/sftim.h"
#include "godhand/newlibStdlib.h"
#include "godhand/criAix.h"

extern int GetField0OrZero_346828(void *a0);
extern void func_00345DF0(void *a0);
extern void mwPlyLinkStm(void *a0, int a1);
extern int MWSFSVM_Error(char *a0);
extern void ADXT_SetSvrFreq(int a0, int a1);
extern void SFHDS_ProcessHdr(void *a0);
extern void sfhds_SetMvInf(void *a0);
extern void SFTIM_Pause(void);
extern int sfpl2_TrPause(void *a0, void *a1);

__attribute__((section(".text.func_00345EE0")))
int func_00345EE0(char *a0) {
    if (GetField0OrZero_346828(a0) != 1) {
        return MWSFSVM_Error(D_00458088);
    }
    func_00345DF0(a0);
    mwPlyLinkStm(a0, 0);
    *(int*)(a0 + 0x74) = 0;
    return func_00335950(*(int*)(a0 + 0x48));
}

__attribute__((section(".text.MWSST_CalcWorkSize")))
int MWSST_CalcWorkSize(void *a0, int a1, int a2, int a3) {
    int r = 0;
    char *p = func_00348938(a0);
    if (p != 0) {
        int (*fp)(int, int, int) = *(int (**)(int, int, int))(p + 8);
        if (fp != 0) {
            r = fp(a1, a2, a3);
        }
    }
    return r;
}

__attribute__((section(".text.sfadxt_SetSvrFreq")))
void sfadxt_SetSvrFreq(char *a0) {
    char *s1 = *(char **)(a0 + 0x2004);
    int s0 = *(int *)(s1 + 0);
    int ret = GetArrayElemA0C_35A1C8(a0, 0x1B);
    if (*(int *)(s1 + 0x44) != ret) {
        *(int *)(s1 + 0x44) = ret;
        ADXT_SetSvrFreq(s0, ret);
    }
}

__attribute__((section(".text.SFHDS_ReprocessHdr")))
void SFHDS_ReprocessHdr(SftimHn *hn) {
    SfdHdInf *hdr = &hn->hdr;
    SfdHdInf *r = (SfdHdInf *)sfhds_GetHd(hn);
    if (r != 0) {
        sfhds_CopyFhd(hdr, r);
        SFHDS_ProcessHdr(hdr);
        sfhds_SetMvInf(hn);
    }
}

__attribute__((section(".text.mpegError")))
int mpegError(void *mp, void *cb, SftimHn *hn) {
    D_00766C70 = 1;
    memcpy(D_00766C78, cb, sizeof(SfdMpegErr));
    memcpy(&hn->mpv.work->err, cb, sizeof(SfdMpegErr));
    SFLIB_SetErr(hn, 0xFF000F40);
    return 1;
}

__attribute__((section(".text.sfpl2_PauseExec")))
int sfpl2_PauseExec(void *a0, void *a1) {
    unsigned int x = *(int *)((char *)a0 + 0x4C) - 3;
    if (x >= 2) {
        return 0;
    }
    SFTIM_Pause();
    return sfpl2_TrPause(a0, a1);
}

__attribute__((section(".text.SFPLY_AddDecPic")))
void SFPLY_AddDecPic(SftimHn *hn, int n, int picType) {
    SfdErr *inf = &hn->errInf;
    SfdPicCntFn fp;
    inf->nDec = inf->nDec + n;
    fp = (SfdPicCntFn)GetArrayElemA0C_35A1C8(hn, 0x24);
    if (fp != 0) {
        fp(hn, picType, inf);
    }
}

__attribute__((section(".text.SFPLY_AddSkipPic")))
void SFPLY_AddSkipPic(SftimHn *hn, int n, int picType) {
    SfdErr *inf = &hn->errInf;
    SfdPicCntFn fp;
    inf->nSkip = inf->nSkip + n;
    fp = (SfdPicCntFn)GetArrayElemA0C_35A1C8(hn, 0x25);
    if (fp != 0) {
        fp(hn, picType, inf);
    }
}

__attribute__((section(".text.aixp_stop_track")))
void aixp_stop_track(AixpHn *hn) {
    int i;

    for (i = 0; i < hn->ntrk; i++)
        ADXT_Stop(hn->adxt[i]);
}
