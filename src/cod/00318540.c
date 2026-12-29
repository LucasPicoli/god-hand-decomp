/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/cGameObj.h"
#include "godhand/iopReq.h"
#include "godhand/eeKernelFn.h"
#include "godhand/criCbTbl.h"
#include "godhand/criStm.h"


__attribute__((section(".text.func_00318540")))
int func_00318540(cGameObj *a0) {
    int v1 = a0->objFlags;
    v1 |= 0x80000;
    *(char*)((char*)a0+0x2F4) = 0;
    a0->objFlags = v1;
    *(char*)((char*)a0+0x2F5) = 0;
    *(char*)((char*)a0+0x2F6) = 0;
    *(char*)((char*)a0+0x2F7) = 0;
    a0->unk4D0 = 0;
    *(int*)((char*)a0+0x4D4) = 0;
    return 1;
}

__attribute__((section(".text.srd_reset_obj")))
void srd_reset_obj(void) {
    int tmp = D_003D8448;
    (void)tmp;
    func_003A52F0(&D_003D8410, 0, 0x38);
}


extern char D_00453E30[];
extern char D_00453E70[];

/* Gives the sector-read object back. A pointer to anything else is only reported. A request that is
 * waiting or being read is reported too, and the object is reset all the same.
 * srd_reset_obj has to be defined earlier in this file: with only its prototype, 41 for 40
 * instructions. */
__attribute__((section(".text.SRD_Destroy")))
void SRD_Destroy(IopReq *srd)
{
    Forward33B568_33B688();
    if (srd != &D_003D8410) {
        func_003B1F28(D_00453E30, srd, &D_003D8410);
    } else {
        if (srd->state != SRD_STAT_IDLE && srd->state != SRD_STAT_DONE &&
            srd->state != SRD_STAT_ERR) {
            func_003B1F28(D_00453E70);
        }
        srd_reset_obj();
        D_003D8410.used = 0;
        D_003D8474++;
    }
    Forward33B5C8_33B6B8();
}

__attribute__((section(".text.htCiSetOpenMode")))
void htCiSetOpenMode(int a0) {
    if (a0 == 0) {
        D_003DA390 = 0x8001;
    } else if (a0 == 1) {
        D_003DA390 = a0;
    } else {
        D_003DA390 = 0x8001;
    }
}
