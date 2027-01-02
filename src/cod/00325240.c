/* cygnus-2.96 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/sftim.h"
#include "godhand/SfdLibWork.h"
#include "godhand/criAix.h"
#include "godhand/MpsDec.h"

extern int iReferThreadStatus(int, int *);
extern void iWakeupThread_3B0A40(int);
extern int MPSLIB_CheckHn(int);
extern int WakeupThread(int thid);

__attribute__((section(".text.func_00325240")))
void func_00325240(int a0) {
    int local[12];
    int status;
    if (a0 != 0) {
        iReferThreadStatus(a0, local);
        status = local[0];
        if (status == 4 || status == 0xC)
            iWakeupThread_3B0A40(a0);
    }
}

__attribute__((section(".text.MPS_SetPesFn")))
void MPS_SetPesFn(MpsDec *d, void (*fn)(void *obj, int streamId, long long pts), void *obj) {
    if (MPSLIB_CheckHn((int)d) == 0) { /* (int): as declared above */
        d->pktCb = fn;
        d->pktCbObj = obj;
    }
}

__attribute__((section(".text.sftim_ResetVtimeTmr")))
void sftim_ResetVtimeTmr(void *a0, int a1) {
    if (GetArrayElemA0C_35A1C8(a0, 0x47) == 1)
        *(int *)(a1 + 0x2D0) = *(volatile int *)(a1 + 0x2A8);
    else
        *(int *)(a1 + 0x2D0) = *(volatile int *)(a1 + 0x2DC);
}

__attribute__((section(".text.func_00325290")))
void func_00325290(int a0) {
    struct ThreadParam info;
    if (a0 != 0) {
        ReferThreadStatus(a0, &info);
        if (info.status == 4 || info.status == 0xC) {
            WakeupThread(a0);
        }
    }
}

__attribute__((section(".text.sftim_IsTakeOffExecTime")))
void sftim_IsTakeOffExecTime(int a0, int a1, int a2, int *a3) {
    volatile int *t0 = (volatile int *)(a0 + 0xD30);
    int *dp = (int *)&D_003EE270; /* (int *): dp is an int * here, for its raw offsets */
    if (t0[0xB3] < 0) {
        t0[0xB3] = 0;
        *a3 = 1;
    } else {
        if (UTY_CmpTime(a1, a2, t0[0xB3], dp[2]) != 0) {
            *a3 = 1;
        } else {
            *a3 = 0;
        }
    }
}

__attribute__((section(".text.sfply_StatPlay")))
int sfply_StatPlay(int a0) {
    int mode, ret;
    if (sfply_ChkFin(a0) != 0) {
        return *(int *)(a0 + 0x48);
    }
    if (sfply_ChkBpa(a0) != 0) {
        return *(int *)(a0 + 0x48);
    }
    mode = *(int *)(a0 + 0x4C);
    ret = *(int *)(a0 + 0x48);
    if (mode >= 2) {
        if (mode >= 5) {
            if (mode == 6) {
                ret = 6;
            }
        }
    }
    return ret;
}

typedef void (*VFN)();

__attribute__((section(".text.sfadxt_PutDataChunk")))
void sfadxt_PutDataChunk(int *thisp, int flag, void *arg) {
    int buf[4];
    if (flag == 0) {
        (*(VFN)(*(int *)(*(char **)thisp + 0x1C)))(thisp);
    } else {
        /* (SjChunk *): buf is an int array here */
        SJ_SplitChunk(arg, flag, arg, (SjChunk *)buf);
        (*(VFN)(*(int *)(*(char **)thisp + 0x20)))(thisp, 1, arg);
        (*(VFN)(*(int *)(*(char **)thisp + 0x1C)))(thisp, 0, buf);
    }
}
