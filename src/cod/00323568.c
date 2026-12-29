/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/criStm.h"
#include "godhand/criFs.h"
#include "godhand/adxPly.h"

extern void func_00330910(void *a0);
extern void ADXSTM_ReleaseFile(int a0);
extern void (*D_003D1420)(AdxPly *adxt);
extern void func_00335950(struct LSC_OBJ *lsc);
extern unsigned int strlen(const char *a0);
extern void toUpperStr(char *a0);
extern int isExistDev(char *a0, int a1);
extern char D_00756080[];

__attribute__((section(".text.cvFsClose")))
void cvFsClose(void *a0) {
    void (*fn)(int);
    if (a0 == 0) {
        cvFsError(D_004532D8);
        return;
    }
    fn = (void (*)(int))(*(int **)a0)[5];
    if (fn != 0) {
        fn(*(int *)((char *)a0 + 4));
        func_00330910(a0);
        return;
    }
    cvFsError(D_004532F8);
}

__attribute__((section(".text.adxf_SetFileInfoRange")))
int adxf_SetFileInfoRange(void *a0, char *a1, void *a2, int a3, int t0) {
    *(void **)((char *)a0 + 0x34) = a2;
    *(int *)((char *)a0 + 0x30) = a3;
    *(char **)((char *)a0 + 0x38) = a1;
    *(int *)((char *)a0 + 0x3C) = a3;
    *(int *)((char *)a0 + 0x40) = t0;
    *(int *)((char *)a0 + 0x14) = 0;
    ADXSTM_BindFile(*(ADXStm **)((char *)a0 + 4), a1, a2, a3, t0);
    if (func_00328098(*(ADXStm **)((char *)a0 + 4)) == 4) {
        ADXSTM_ReleaseFile(*(int *)((char *)a0 + 4));
        return -1;
    }
    *(int *)((char *)a0 + 0xC) = t0;
    *(int *)((char *)a0 + 0x10) = t0 << 11;
    return 0;
}

__attribute__((section(".text.func_00323568")))
int func_00323568(void *a0, char *a1, void *a2) {
    if (a1 == 0) {
        func_0033F130(D_00451658);
        return -1;
    }
    *(void **)((char *)a0 + 0x34) = a2;
    *(char **)((char *)a0 + 0x38) = a1;
    *(int *)((char *)a0 + 0x14) = 0;
    ADXSTM_BindFile(*(ADXStm **)((char *)a0 + 4), a1, a2, 0, 0xFFFFF);
    if (func_00328098(*(ADXStm **)((char *)a0 + 4)) == 4) {
        ADXSTM_ReleaseFile(*(int *)((char *)a0 + 4));
        return -1;
    }
    {
        int d40 = func_00328D40(*(int *)((char *)a0 + 4));
        int d80;
        *(int *)((char *)a0 + 0x10) = d40;
        d80 = func_00328D80(*(int *)((char *)a0 + 4));
        *(int *)((char *)a0 + 0x3C) = 0;
        *(int *)((char *)a0 + 0xC) = d80;
        *(int *)((char *)a0 + 0x40) = d80;
        return 0;
    }
}

__attribute__((section(".text.adxt_Stop")))
void adxt_Stop(AdxPly *adxt) {
    if (adxt == 0) {
        func_0033F130(D_00452060);
        return;
    }
    if (D_003D1420 != 0) {
        ADXSJD_Stop(adxt->sjd);
        D_003D1420(adxt);
    }
    if (adxt->stm != 0)
        ADXSTM_ReleaseFileNw(adxt->stm);
    if (adxt->pmode == 4) {
        func_00335950(adxt->lsc);
        if (adxt->sji != 0)
            adxt->sji->vt->reset(adxt->sji);
    }
    adxt_StopWithoutLsc(adxt);
}

__attribute__((section(".text.cvFsSetDefDev")))
void cvFsSetDefDev(char *a0) {
    int len;
    if (a0 == 0) {
        cvFsError(D_004531C8);
        return;
    }
    len = strlen(a0);
    if (len == 0) {
        D_00756080[0] = 0;
        return;
    }
    toUpperStr(a0);
    if (isExistDev(a0, len) == 1) {
        func_003A5148(D_00756080, a0, len + 1);
        return;
    }
    cvFsError(D_004531F0);
}
