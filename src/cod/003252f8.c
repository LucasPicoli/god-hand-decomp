/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/eeKernel.h"
#include "godhand/lsc.h"

extern const char D_00454458[];
extern int ResumeThread(int thid);

__attribute__((section(".text.LSC_ResetEntry")))
void LSC_ResetEntry(LSC_OBJ *p)
{
    if (p == 0) {
        LSC_CallErrFunc(D_00454C78);
        return;
    }
    if (p->stat != 0) return;
    p->wpos = 0;
    p->rpos = 0;
    p->nstm = 0;
}

__attribute__((section(".text.func_00332E68")))
int func_00332E68(int *hn)
{
    if (hn == 0) {
        func_00332808(hn, D_00454458);
        return 0;
    }
    return hn[3];
}

__attribute__((section(".text.adxm_ResumeThread")))
int adxm_ResumeThread(int thid)
{
    struct ThreadParam info;
    int ret = 0;
    if (thid != 0) {
        ReferThreadStatus(thid, &info);
        if (info.status == 8 || info.status == 0xC) ret = ResumeThread(thid);
    }
    return ret;
}
