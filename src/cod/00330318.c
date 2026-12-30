/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/devPath.h"
#include "godhand/criFs.h"
#include "godhand/iopReq.h"

extern void func_00330910(int *hn);
extern void func_00334008(void *hn, const char *msg);
extern void htci_zero_padding(void *hn);
extern void CdSrd_finishRead(void);
extern const char D_00454960[];

extern char D_00453470[];
extern char D_004534C0[];
extern char D_004534E8[];

/* Passes msg to the error callback. */
__attribute__((section(".text.cvFsError")))
void cvFsError(const char *msg)
{
    cvFsCallUsrErrFn(&D_003D8408, msg, 0);
}

__attribute__((section(".text.cvFsAddDev")))
void cvFsAddDev(char *name, void *openfn, int arg)     /* arg: 0, not read */
{
    CvFsDevIf *dev;
    void (*initfn)(CvFsErrFn, int);
    int unused = D_003D8400;

    if (name == 0) {
        cvFsError(D_00453128);
        return;
    }
    if (openfn == 0) {
        cvFsError(D_00453150);
        return;
    }
    dev = addDevice(name, openfn);
    if (dev == 0) {
        cvFsError(D_00453178);
        return;
    }
    initfn = dev->setErrFn;
    if (initfn != 0) {
        initfn(cvFsCallUsrErrFn, 0);
    }
}

__attribute__((section(".text.cvFsOpen")))
int *cvFsOpen(char *fname, int mode, int arg)
{
    char dev[304];
    char name[304];
    int *hn;
    CvFsDevIf *dv;
    int (*openfn)(char *, int, int);

    if (fname == 0) {
        cvFsError(D_00453218);
        return 0;
    }
    getDevName(dev, name, fname);
    if (name[0] == 0) {
        cvFsError(D_00453218);
        return 0;
    }
    hn = allocCvFsHn();
    if (hn == 0) {
        cvFsError(D_00453238);
        return 0;
    }
    dv = variousProc(dev, name, fname);
    hn[0] = (int)dv;
    if (dv == 0) {
        func_00330910(hn);
        cvFsError(D_00453280);
        return 0;
    }
    openfn = dv->open;
    if (openfn != 0) {
        hn[1] = openfn(name, mode, arg);
    } else {
        func_00330910(hn);
        cvFsError(D_004532A0);
        return 0;
    }
    if (hn[1] == 0) {
        func_00330910(hn);
        cvFsError(D_004532B8);
        return 0;
    }
    return hn;
}

/* The size of the file "device:path" names, asked of its device. A null name, an empty file name
 * and a device without a getFileSize entry are reported and give 0. A missing device is only
 * reported: retail goes on and reads the entry through the null pointer (0x330DD4).
 * cvFsError has to be defined above: with only its declaration, the branch at 0x330D98 comes out as
 * bnezl, 1 word differs (of 47). recvx-decomp's cri_cvfs.c has the two in one file as well. */
__attribute__((section(".text.cvFsGetFileSize")))
int cvFsGetFileSize(const char *name)
{
    char dev[0x130];
    char fname[0x130];
    CvFsDevIf *dv;
    int size; /* our guess, as recvx-decomp has it: returning the call directly, 45 for 47
               * instructions */

    if (name == 0) {
        cvFsError(D_00453470);
        return 0;
    }
    getDevName(dev, fname, name);
    if (fname[0] == 0) {
        cvFsError(D_00453470);
        return 0;
    }
    dv = variousProc(dev, fname, name);
    if (dv == 0) {
        cvFsError(D_004534C0);
    }
    if (dv->getFileSize != 0) {
        size = dv->getFileSize(fname);
    } else {
        cvFsError(D_004534E8);
        return 0;
    }
    return size;
}

__attribute__((section(".text.htCiReqRd")))
int htCiReqRd(HtCiHn *hn, int nsct, void *buf)
{
    long lim;
    int n;
    int d;
    int mode;

    if (hn == 0) { func_00334008(hn, D_00454960); return 0; }
    if (nsct < 0) { func_00334008(hn, D_00454978); return 0; }
    if (buf == 0) { func_00334008(hn, D_00454998); return 0; }
    if (htci_is_exec_hn(hn) == 1) return 0;
    if (hn->stat == 2) return 0;
    if (nsct == 0) {
        hn->stat = 1;
        return 0;
    }
    hn->req = SRD_Create();
    if (hn->req == 0) return 0;
    hn->buf = buf;
    d = hn->fsct - hn->ofs;
    n = (nsct < d) ? nsct : d;
    hn->rqsct = n;
    lim = nsct << 11;
    if ((unsigned long)hn->fsize < (unsigned long)lim) lim = hn->fsize;
    htci_zero_padding(hn);
    if (SRD_ReqRdHst(hn->req, hn->fd, hn->ofs, lim, buf) == 0) return 0;
    mode = D_003DA390;
    if (mode == 1) {
        SRD_WaitForExecServer();
        CdSrd_finishRead();
        hn->ofs = hn->ofs + hn->rqsct;
        SRD_Destroy(hn->req);
        hn->req = 0;
        hn->stat = mode;
        hn->rdsct = hn->rqsct;
    } else {
        hn->stat = 2;
        hn->rdsct = 0;
    }
    hn->unk14 = 0;
    return hn->rqsct;
}
