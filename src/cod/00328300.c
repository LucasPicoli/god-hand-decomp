/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/Obj3290Pool.h"
#include "godhand/criFs.h"
#include "godhand/criCbTbl.h"
#include "godhand/eeKernelFn.h"
#include "godhand/iopReq.h"

extern int Obj3270_GetVia4_0033CE98_77A0(int a0);

__attribute__((section(".text.adxstm_StopNw")))
void adxstm_StopNw(ADXStm *stm) {
    Obj3290_Tramp_0033E678_9028();
    if (stm->stat == ADXSTM_STAT_BUSY && stm->reading == 1) {
        stm->stopReq = 1;
        if (stm->unk47 == 1) {
            stm->unk47 = 0;
        }
    } else {
        stm->stat = 1;
    }
    Obj3290_Tramp_0033E690_9040();
}

__attribute__((section(".text.adxt_set_outpan")))
int adxt_set_outpan(void *a0) {
    if (Obj3270_GetVia4_0033CE98_77A0(*(int*)((char*)a0 + 4)) == 1) {
        return func_0032A6D0(a0, 0, *(short*)((char*)a0 + 0x42));
    } else {
        func_0032A6D0(a0, 0, *(short*)((char*)a0 + 0x42));
        return func_0032A6D0(a0, 1, *(short*)((char*)a0 + 0x44));
    }
}

__attribute__((section(".text.func_00330B48")))
int func_00330B48(int *a0) {
    int s0;
    if (a0 == 0) {
        cvFsError(D_00453310);
        return 0;
    }
    {
        int (*fp)(int) = (int (*)(int))*(int*)(*(int*)a0 + 0x1C);
        if (fp != 0) {
            s0 = fp(a0[1]);
        } else {
            s0 = 0;
            cvFsError(D_00453330);
        }
    }
    return s0;
}

__attribute__((section(".text.func_00330BB0")))
int func_00330BB0(int *a0) {
    int s0;
    if (a0 == 0) {
        cvFsError(D_00453348);
        return 0;
    }
    {
        int (*fp)(int) = (int (*)(int))*(int*)(*(int*)a0 + 0x18);
        if (fp != 0) {
            s0 = fp(a0[1]);
        } else {
            s0 = 0;
            cvFsError(D_00453368);
        }
    }
    return s0;
}

__attribute__((section(".text.func_00330C18")))
int func_00330C18(int *a0) {
    int s0;
    if (a0 == 0) {
        cvFsError(D_00453380);
        return 0;
    }
    {
        int (*fp)(int) = (int (*)(int))*(int*)(*(int*)a0 + 0x20);
        if (fp != 0) {
            s0 = fp(a0[1]);
        } else {
            s0 = 0;
            cvFsError(D_004533A0);
        }
    }
    return s0;
}

__attribute__((section(".text.SRD_Break")))
void SRD_Break(IopReq *srd) {
    Forward33B568_33B688();
    if (srd == 0) {
        func_003B1F28(D_00453EB0);
    } else if (srd->break_flg == 1) {
        func_003B1F28(D_00453ED0);
    } else {
        srd->break_flg = 1;
    }
    Forward33B5C8_33B6B8();
}

__attribute__((section(".text.SRD_WaitForExecServer")))
void SRD_WaitForExecServer(void) {
    D_003D8460 = 0;
    while (1) {
        if (D_003D844C != 1) {
            return;
        }
        D_003D8460 = D_003D8460 + 1;
        if (0x19640000U < D_003D8460) {
            func_003B1F28(D_00453F98);
            return;
        }
    }
}
