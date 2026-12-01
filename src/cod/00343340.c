/* cygnus-2.96 matched TU. */
#include "godhand/mwsfHn.h"

typedef struct MwsfdCrePrm {
    int ftype;          /* 0x00 */
    int unk04;          /* 0x04 */
    int f08;            /* 0x08 */
    int f0C;            /* 0x0C */
    int f10;            /* 0x10 */
    int pad14[4];       /* 0x14..0x23 */
    int f24;            /* 0x24 */
} MwsfdCrePrm;

typedef struct SfdCrePrm {
    int f00;            /* 0x00 */
    void *f04;          /* 0x04 */
    int f08;            /* 0x08 */
    int f0C;            /* 0x0C */
    int f10;            /* 0x10 */
    int f14;            /* 0x14 */
    int f18;            /* 0x18 */
    int f1C;            /* 0x1C */
    void *f20;          /* 0x20 */
    int f24;            /* 0x24 */
    int f28;            /* 0x28 */
    int f2C;            /* 0x2C */
    int f30;            /* 0x30 */
    int f34;            /* 0x34 */
    int f38;            /* 0x38 */
    void *f3C;          /* 0x3C */
    int f40;            /* 0x40 */
} SfdCrePrm;

typedef struct SfdMpvPara {
    int f00;            /* 0x00 */
    int f04;            /* 0x04 */
    int f08;            /* 0x08 */
    int f0C;            /* 0x0C */
    void *f10;          /* 0x10 */
    int f14;            /* 0x14 */
    int f18;            /* 0x18 */
    int f1C;            /* 0x1C */
    void *f20;          /* 0x20 */
} SfdMpvPara;

typedef struct SfdAdxtPara {
    int f00;            /* 0x00 */
    int f04;            /* 0x04 */
    void *f08;          /* 0x08 */
    int f0C;            /* 0x0C */
    void *f10;          /* 0x10 */
    int f14;            /* 0x14 */
    void *f18;          /* 0x18 */
} SfdAdxtPara;

typedef struct MwsfdHnCre {
    char pad000[0x1A4];
    void *f1A4;         /* 0x1A4 */
    int f1A8;           /* 0x1A8 */
    char pad1AC[0x1C4 - 0x1AC];
    void *f1C4;         /* 0x1C4 */
    int f1C8;           /* 0x1C8 */
    int f1CC;           /* 0x1CC */
    char pad1D0[0x2D0 - 0x1D0];
    void *f2D0;         /* 0x2D0 */
    int f2D4;           /* 0x2D4 */
} MwsfdHnCre;

extern SfdCrePrm D_003EC6B0;
extern SfdCrePrm D_003EC6F8;
extern SfdCrePrm D_003EC740;
extern SfdMpvPara D_003EC788;
extern SfdAdxtPara D_003EC7B0;
extern int D_003EC7CC;

extern void *D_00758A08;
extern int D_00758A0C;
extern int D_00758A10;
extern int D_00758A14;
extern int D_00758A18;
extern int D_00758A1C;
extern int D_00758A20;
extern int D_00758A24;
extern int D_00758A28;

extern char D_00457230[];
extern char D_00457250[];
extern char D_00457270[];
extern char D_004572A0[];
extern char D_004572C8[];

extern void mwsfcre_CalcWorkStmBuf(MwsfdCrePrm *prm, int *a1, int *a2, int *a3, int *a4, int *a5, int *a6);
extern void mwsfcre_CalcWorkFrmBuf(MwsfdCrePrm *prm, int *a1, int *a2);
extern void func_00342E50(MwsfdCrePrm *prm, int *a1, int *a2, int *a3);
extern int func_00342E80(void);
extern void *func_00344568(MwsfdHnCre *hn, int size);
extern int mwsfcre_MallocRfb(MwsfdHnCre *hn, MwsfdCrePrm *prm, int *rfb);
extern int mwsfcre_MallocTab(MwsfdHnCre *hn, MwsfdCrePrm *prm, int *tab);
extern int mwsfcre_IsPlayAudio(int ftype);
extern void mwsfcre_AllFree(MwsfdHnCre *hn);
extern void mwsfcre_CalcFrmRes(MwsfdCrePrm *prm, int *w, int *h, int *dw, int *dh);
extern int mwsfcre_ConvBufFmtFromMwsfd(int fmt);
extern void SFD_SetMpvParaTbl(SfdMpvPara *mpv, int *rfb, int *tab);
extern void SFD_SetAdxtPara(SfdAdxtPara *adxt);
extern void Obj0000_Set_D_003EE2F4_356348(int v);
extern void *func_00358228(SfdCrePrm *prm, int a1);
extern int func_0034DE20(void *sfd, void (*cb)(int, int), MwsfdHnCre *hn);
extern void func_00345848(int obj, int err);
extern void *MWSKG_Create(void *buf, int size);
extern void mwsfcre_SetupInnerPicUsrBuf(MwsfdHnCre *hn, void *buf, int size, int align);

/* Allocates stream, frame, audio, and auxiliary buffers and creates the SFD playback handle.
 * Frees all allocations and returns 0 on buffer failure; reports error and returns 0 if
 * SFD creation, callback registration, or MWSKG_Create fails. */
__attribute__((section(".text.func_00343340")))
void *func_00343340(MwsfdHnCre *hn, MwsfdCrePrm *prm)
{
    SfdCrePrm sfdPrm;
    int rfb[4];
    int tab[16];
    int szA0;
    int szA4;
    int szA8;
    int frmW;
    int frmH;
    int dispW;
    int dispH;
    void *buf1;
    void *buf2;
    int rfbRet;
    int tabRet;
    void *bufAudio1;
    void *bufAudio2;
    int ftype;
    int f10;
    int f08;
    int f0C;
    void *bufA0;
    void *bufA4;
    void *bufA8;
    int sz2E80;
    void *buf2E80;
    void *buf800;
    int bufFmt;
    void *sfd;

    f10 = prm->f10;
    ftype = prm->ftype;
    f08 = prm->f08;
    f0C = prm->f0C;

    mwsfcre_CalcWorkStmBuf(prm, &D_00758A0C, &D_00758A10, &D_00758A14, &D_00758A18, &D_00758A28, &D_00758A24);
    mwsfcre_CalcWorkFrmBuf(prm, &D_00758A1C, &D_00758A20);
    func_00342E50(prm, &szA0, &szA4, &szA8);
    sz2E80 = func_00342E80();

    buf1 = func_00344568(hn, D_00758A10 + (D_00758A14 + D_00758A18 + 0x40));
    buf2 = func_00344568(hn, D_00758A0C + 0x40);
    rfbRet = mwsfcre_MallocRfb(hn, prm, rfb);
    tabRet = mwsfcre_MallocTab(hn, prm, tab);

    if (mwsfcre_IsPlayAudio(ftype) == 1) {
        bufAudio1 = func_00344568(hn, D_00758A28);
        bufAudio2 = func_00344568(hn, D_00758A24);
    } else {
        bufAudio1 = 0;
        bufAudio2 = 0;
    }

    buf800 = func_00344568(hn, 0x800);
    bufA0 = func_00344568(hn, szA0);
    bufA4 = func_00344568(hn, szA4);
    bufA8 = func_00344568(hn, szA8);
    buf2E80 = func_00344568(hn, sz2E80);

    if (buf1 == 0 || buf2 == 0 || rfbRet != 0 || tabRet != 0 ||
        bufA0 == 0 || bufA4 == 0 || buf800 == 0 || buf2E80 == 0 || bufA8 == 0) {
        MWSFSVM_Error(D_00457230);
        mwsfcre_AllFree(hn);
        return 0;
    }

    if (mwsfcre_IsPlayAudio(ftype) == 1) {
        if (bufAudio1 == 0 || bufAudio2 == 0) {
            MWSFSVM_Error(D_00457250);
            mwsfcre_AllFree(hn);
            return 0;
        }
    }

    D_00758A08 = (void *)(((unsigned int)buf2 + 0x3F) & ~0x3F);
    mwsfcre_CalcFrmRes(prm, &frmW, &frmH, &dispW, &dispH);

    D_003EC788.f00 = dispW;
    D_003EC788.f04 = dispH;
    D_003EC788.f08 = frmW;
    D_003EC788.f0C = frmH;
    D_003EC788.f10 = 0;
    D_003EC788.f14 = frmW;
    D_003EC788.f18 = frmH;
    D_003EC788.f1C = f10;
    D_003EC788.f20 = 0;
    D_003EC7B0.f08 = bufAudio1;
    D_003EC7B0.f18 = bufAudio2;

    switch (ftype) {
    case 1:
        sfdPrm = D_003EC6B0;
        hn->f1C4 = D_00758A08;
        hn->f1C8 = D_00758A0C - D_003EC7CC;
        hn->f1CC = D_003EC7CC;
        break;
    case 2:
        sfdPrm = D_003EC6F8;
        hn->f1C4 = D_00758A08;
        hn->f1C8 = D_00758A0C - 0x800;
        hn->f1CC = 0x800;
        break;
    case 3:
        sfdPrm = D_003EC740;
        hn->f1C4 = D_00758A08;
        hn->f1C8 = D_00758A0C - D_003EC7CC;
        hn->f1CC = D_003EC7CC;
        break;
    }

    sfdPrm.f28 = D_003EC7CC;
    if (D_00758A10 != 0) {
        D_00758A10 -= D_00758A10 % D_003EC7CC;
    }

    bufFmt = mwsfcre_ConvBufFmtFromMwsfd(prm->f24);
    sfdPrm.f04 = buf1;
    sfdPrm.f08 = D_00758A10;
    sfdPrm.f0C = D_00758A14;
    sfdPrm.f10 = D_00758A18;
    sfdPrm.f2C = f10;
    sfdPrm.f30 = f08;
    sfdPrm.f34 = f0C;
    sfdPrm.f38 = bufFmt;
    sfdPrm.f3C = bufA0;
    sfdPrm.f40 = szA0;

    SFD_SetMpvParaTbl(&D_003EC788, rfb, tab);
    if (ftype == 1) {
        SFD_SetAdxtPara(&D_003EC7B0);
    }

    Obj0000_Set_D_003EE2F4_356348(1);
    sfd = func_00358228(&sfdPrm, 0);
    if (sfd == 0) {
        MWSFLIB_SetErrCode(-0x131);
        MWSFSVM_Error(D_00457270);
        return 0;
    }

    if (func_0034DE20(sfd, func_00345848, hn) != 0) {
        MWSFLIB_SetErrCode(-0x12F);
        MWSFSVM_Error(D_004572A0);
        return 0;
    }

    hn->f2D0 = MWSKG_Create(bufA4, szA4);
    if (hn->f2D0 == 0) {
        MWSFSVM_Error(D_004572C8);
        return 0;
    }

    hn->f1A4 = buf2E80;
    hn->f1A8 = sz2E80;
    mwsfcre_SetupInnerPicUsrBuf(hn, buf800, 0x800, 0x40);
    hn->f2D4 = 0;

    return sfd;
}
