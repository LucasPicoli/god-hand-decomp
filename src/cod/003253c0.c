/* cygnus-2.96 matched TU. */
#include "godhand/adxm.h"
#include "godhand/adxmThread.h"
#include "godhand/globals.h"

/* 0x3253C0, 164 bytes, ADX manager: creates and starts the "safe" server thread at its
 * configured priority. */
__attribute__((section(".text.adxm_SetupSafeThrd")))
void adxm_SetupSafeThrd(void)
{
    struct ThreadParam param;

    param.entry = adxm_safe_proc;
    param.stack = D_003C81D0;
    param.stackSize = 0x800;
    param.initPriority = D_003CF9D8;
    param.gpReg = D_00468CF0;
    D_003C8138 = CreateThread(&param);
    /* A volatile read whose value retail drops: lw $v0 at 0x32541C, before the call's own read
     * at 0x325424, and lw $v1 at 0x325440 below. 3s-decomp's adx_mps2.c has both statements. */
    D_003C8138;
    StartThread_3B0BA8(D_003C8138, 0);
    if (D_003C8138 != 0) {
        adxm_SuspendThread(D_003C8138);
        D_003C8138;
    }
    ChangeThreadPriority(D_003C8138, D_003C80B0.b);
}
