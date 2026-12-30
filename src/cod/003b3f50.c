/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/globals.h"
#include "godhand/newlibStdlib.h"
#include "godhand/sceFs.h"
#include "godhand/sif.h"

/* Bind to the IOP's file server and give it the two reply buffers. */
__attribute__((section(".text.sceFsInit")))
int sceFsInit(void)
{
    PoffCb *cb = &D_00781740;
    sceFsIob *iob;
    int oldei;
    int ver;
    int i;
    sceSifInitRpc(0);
    cb->fn = 0;
    cb->arg = 0;
    oldei = DIntr();
    sceSifAddCmdHandler(0x80000011, _sceFs_Rcv_Intr, D_00781700);
    sceSifAddCmdHandler(0x80000013, _sceFs_Poff_Intr, cb);
    if (oldei)
        EIntr();
    for (;;) {
        if (sceSifBindRpc(&D_007816C0, 0x80000001, 0) < 0)
            return -22;
        if (D_007816C0.server != 0)
            break;
        for (i = 0x100000; i != -1; i--)
            ;
    }
    _sceFsIobSemaMK();
    WaitSema(D_003FAEE8);
    for (iob = D_007814C0; iob < D_007814C0 + 32; iob++)
        iob->flags = 0;
    SignalSema(D_003FAEE8);
    D_0077FF80[0] = D_00780C40[0];
    D_0077FF80[1] = D_00780C40[1];
    if (sceFsSifCallRpc(&D_007816C0, 0xFF, 0, D_0077FF80, 8, D_00780C00, 8, 0, 0, 0) < 0)
        return 0xFFFEFFFF;
    memcpy(D_007816E8, UNCACHED(D_00780C00), 4);
    memcpy(&ver, UNCACHED(D_00780C00 + 4), 4);
    D_003FAEE0 = ver == 2;
    D_003FAEDC = 1;
    return 0;
}
