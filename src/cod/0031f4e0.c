/* cygnus-2.96 matched TU. */
#include "godhand/mwsfsvr.h"
#include "godhand/MpvHandle.h"
#include "godhand/adxm.h"
#include "godhand/adxbObj.h"
#include "godhand/adxsjd.h"
#include "godhand/criFs.h"
#include "godhand/mwsfd.h"
#include "godhand/sfbufCnt.h"
#include "godhand/adxPly.h"
#include "godhand/globals.h"
#include "godhand/newlibStdlib.h"

extern void func_00324C50(void);
extern void func_0032AF88(void);
extern void func_0033F590(void);
extern void SfdLib_init(void);
extern void MwsfdSvr_leaveServer(void);
extern void sfadxt_WaitStart(int a, int b);
extern void MPS_Finish(void);
extern void MPV_Finish(void);
extern void SFTIM_ChkRegularTime(void);
extern int *GetD003EEA90_360D18(void);
extern int viBufStopDMA(ViBuf *b);
extern void (*D_003D1418)(void);
extern int D_00456900;
extern int D_003EE07C;
extern void (*D_003F2000)(void);
extern void (*D_003F2008)(void);
extern void (*D_003F2010)(void);
extern void (*D_003F2044)(void);
extern void func_00335B88(int);
extern int (*D_003F2004)(void);

__attribute__((section(".text.func_003248F0")))
int func_003248F0(void) {
    func_00324C50();
    return 0;
}

__attribute__((section(".text.func_00324910")))
int func_00324910(void) {
    func_0032AF88();
    return 0;
}

__attribute__((section(".text.func_00324930")))
int func_00324930(void) {
    func_0033F590();
    return 0;
}

__attribute__((section(".text.htci_filesize_upper")))
int htci_filesize_upper(char *name) {
    return Forward334310_334B20(name) >> 32;
}

__attribute__((section(".text.mfCiGetFileSize")))
int mfCiGetFileSize(int a0) {
    int x;
    MemFile_readMapHeader(a0, &x);
    return x;
}

__attribute__((section(".text.func_00345828")))
int func_00345828(void) {
    SfdLib_init();
    return 0;
}

__attribute__((section(".text.MWSFSVR_GetDecSvrFromIprm")))
int MWSFSVR_GetDecSvrFromIprm(int a0) {
    /* cast: the word at 0x10 is time.decSvr, an enum */
    return (int)GetD003EC7E0_3452B0()->time.decSvr;
}

__attribute__((section(".text.func_00349308")))
int func_00349308(void) {
    MwsfdSvr_leaveServer();
    return 0;
}

__attribute__((section(".text.MWSFD_GetProhibitServer")))
int MWSFD_GetProhibitServer(void) {
    return GetD003EC7E0_3452B0()->flg;
}

__attribute__((section(".text.func_0034B270")))
int func_0034B270(AdxPly *adxt) {
    ADXT_Destroy(adxt);
    return 0;
}

__attribute__((section(".text.SFADXT_Start")))
int SFADXT_Start(int a0) {
    sfadxt_WaitStart(a0, 0);
    return 0;
}

__attribute__((section(".text.func_0034E1B8")))
int func_0034E1B8(void) {
    MPS_Finish();
    return 0;
}

__attribute__((section(".text.func_003506E0")))
int func_003506E0(void) {
    MPV_Finish();
    return 0;
}

__attribute__((section(".text.func_0035AD00")))
int func_0035AD00(void) {
    SFTIM_ChkRegularTime();
    return 0;
}

__attribute__((section(".text.func_00360D50")))
int func_00360D50(void) {
    return *GetD003EEA90_360D18();
}

__attribute__((section(".text.before__C9type_infoRC9type_info")))
int before__C9type_infoRC9type_info(const char **a0, const char **a1) {
    return (unsigned int)func_003A5678(*a0, *a1) >> 31;
}

__attribute__((section(".text.htCiGetFileSize")))
int htCiGetFileSize(char *name) {
    return htCiGetFileSize64(name);
}

__attribute__((section(".text.MWSFLSC_IsFsStatErr")))
int MWSFLSC_IsFsStatErr(void) {
    return func_00335AA0() == 3;
}

__attribute__((section(".text.SFADXT_Stop")))
int SFADXT_Stop(SftimHn *hn) {
    ADXT_Stop(((SfdAdxt *)hn->aud.adxt)->adxt);
    return 0;
}

__attribute__((section(".text.func_00356790")))
int func_00356790(int a0, int a1, SftimHn *hn) {
    viBufStopDMA(&hn->mpv.work->vid.vi);
    return 1;
}

__attribute__((section(".text.func_003567B8")))
int func_003567B8(int a0, int a1, SftimHn *hn) {
    viBufRestartDMA(&hn->mpv.work->vid.vi);
    return 1;
}

__attribute__((section(".text.func_00329848")))
void func_00329848(void)
{
    if (D_003D1418)
        D_003D1418();
}

__attribute__((section(".text.func_00329870")))
void func_00329870(void)
{
    if (D_003D141C)
        /* (void (*)(void)): D_003D141C is a void * in globals.h, and holds a hook */
        ((void (*)(void))D_003D141C)();
}

__attribute__((section(".text.func_00329898")))
void func_00329898(void)
{
    if (D_003D1424)
        /* (void (*)(void)): D_003D1424 is a void * in globals.h, and holds a hook */
        ((void (*)(void))D_003D1424)();
}

__attribute__((section(".text.func_00336CE0")))
void func_00336CE0(void)
{
    if (D_003D1424)
        /* (void (*)(void)): D_003D1424 is a void * in globals.h, and holds a hook */
        ((void (*)(void))D_003D1424)();
}

__attribute__((section(".text.ADXB_CheckSpsd")))
int ADXB_CheckSpsd(Sint8 *ibuf) {
    return func_003A50B4(ibuf, &D_00456900, 4) == 0;
}

__attribute__((section(".text.mwsfrsc_InitVal")))
void mwsfrsc_InitVal(void) {
    D_003EE078 = 1;
    D_003EE07C = 0;
    D_003EE080 = 0;
    D_003EE084 = 0;
}

__attribute__((section(".text.MWSFD_SetProhibitServer")))
void MWSFD_SetProhibitServer(int a0) {
    GetD003EC7E0_3452B0()->flg = a0;
}

__attribute__((section(".text.sfadxt_IsPrepEnd")))
int sfadxt_IsPrepEnd(SftimHn *hn) {
    SfdAdxt *ax = (SfdAdxt *)hn->aud.adxt;
    return GuardedCall_00329FD0_329F98(ax->adxt) == 3;
}

__attribute__((section(".text.SFBUF_RingGetDataSiz")))
int SFBUF_RingGetDataSiz(SftimHn *hn, int ch) {
    SfdRbSpan span;
    SFBUF_RingGetRead(hn, ch, &span);
    return span.len0 + span.len1;
}

__attribute__((section(".text.CFT_SetMaxAlpha")))
void CFT_SetMaxAlpha(int a0) {
    int *p = GetD003EEA90_360D18();
    *p = a0;
}

__attribute__((section(".text.func_0036CCF0")))
void func_0036CCF0(void) {
    if (D_003F2000) {
        D_003F2000();
    }
}

__attribute__((section(".text.func_0036CD48")))
void func_0036CD48(void) {
    if (D_003F2008) {
        D_003F2008();
    }
}

__attribute__((section(".text.func_0036CD70")))
void func_0036CD70(void) {
    if (D_003F2010) {
        D_003F2010();
    }
}

__attribute__((section(".text.func_0036CD98")))
void func_0036CD98(int dev, int id, int val) {
    if (D_003F200C) {
        D_003F200C(dev, id, val);
    }
}

__attribute__((section(".text.func_0036CDC0")))
void func_0036CDC0(int dev, int no, SjObj *sj, void (*cb)(int arg, int ch), int arg) {
    if (D_003F2024) {
        D_003F2024(dev, no, sj, cb, arg);
    }
}

__attribute__((section(".text.func_0036CDE8")))
void func_0036CDE8(int dev, char *buf, int size) {
    if (D_003F2028) {
        D_003F2028(dev, buf, size);
    }
}

__attribute__((section(".text.func_0036CE10")))
void func_0036CE10(int dev, char **buf, int *len) {
    if (D_003F202C) {
        D_003F202C(dev, buf, len);
    }
}

__attribute__((section(".text.func_0036CE68")))
void func_0036CE68(int dev, MpvPicAtr *atr) {
    if (D_003F2034) {
        D_003F2034(dev, atr);
    }
}

__attribute__((section(".text.func_0036CE90")))
void func_0036CE90(int dev, int *bitRate) {
    if (D_003F2038) {
        D_003F2038(dev, bitRate);
    }
}

__attribute__((section(".text.func_0036CEB8")))
void func_0036CEB8(int dev, int *b, int *c, int *x) {
    if (D_003F203C) {
        D_003F203C(dev, b, c, x);
    }
}

__attribute__((section(".text.func_0036CEE0")))
void func_0036CEE0(int dev, int *d, int *e) {
    if (D_003F2040) {
        D_003F2040(dev, d, e);
    }
}

__attribute__((section(".text.func_0036CF08")))
void func_0036CF08(void) {
    if (D_003F2044) {
        D_003F2044();
    }
}

__attribute__((section(".text.atoi")))
int atoi(const char *nptr) {
	return func_003AD0C0(nptr, 0, 0xA);
}

__attribute__((section(".text.func_003B9AF8")))
void func_003B9AF8(void) {
    if (D_003D141C) {
        /* (void (*)(void)): D_003D141C is a void * in globals.h, and holds a hook */
        ((void (*)(void))D_003D141C)();
    }
}

__attribute__((section(".text.ADXSJD_Stop")))
void ADXSJD_Stop(AdxSjd *sjd) {
    ADXB_Stop(sjd->adxb);
    sjd->unk01 = 0;
}

__attribute__((section(".text.ADXB_ExecOneAc3")))
void ADXB_ExecOneAc3(ADX_BASIC *adxb) {
    if (adxb->ac3) {
        D_003E9D20(adxb);
    }
}

__attribute__((section(".text.MWSFLSC_SetFlowLimit")))
void MWSFLSC_SetFlowLimit(int *a0) {
    int v0 = a0[0x12];
    if (v0) {
        func_00335B88(v0);
    }
}

__attribute__((section(".text.func_0036CD18")))
int func_0036CD18(void) {
    if (D_003F2004) {
        return D_003F2004();
    }
    return 0;
}

__attribute__((section(".text.func_0036CE38")))
int func_0036CE38(int dev, SjObj *sj) {
    if (D_003F2030) {
        return D_003F2030(dev, sj);
    }
    return 0;
}

__attribute__((section(".text.func_00325FA8")))
void func_00325FA8(void) {
    if (D_00755C20.fn != 0) {
        D_00755C20.fn(D_00755C20.arg);
    }
}

__attribute__((section(".text.func_00325FD8")))
void func_00325FD8(void) {
    if (D_00755C28.fn != 0) {
        D_00755C28.fn(D_00755C28.arg);
    }
}
