/* sn-2.95.3-136 matched TU. */
#include "godhand/newlibStdio.h"
#include "godhand/libcdvd.h"
#include "godhand/sceFs.h"
#include "godhand/sif.h"
#include "godhand/stlAlloc.h"

/* Reboot the IOP with the disc's module image and set the RPC, CD, file and heap services up
 * again; exit if the IOP heap can't be set up. */
__attribute__((section(".text.func_002BE028")))
void func_002BE028(void)
{
    sceSifInitRpc(0);
    while (sceCdInit(0) == 0)
        ;
    while (sceSifRebootIop(D_0044C008) == 0)
        ;
    while (sceSifSyncIop() == 0)
        ;
    sceSifInitRpc(0);
    while (sceCdInit(0) == 0)
        ;
    sceFsReset();
    sceCdMmode(2);
    sceSifLoadFileReset();
    if (sceSifInitIopHeap() != 0) {
        func_003A6A20(D_0044C028);
        func_0031DB70(-1);
    }
}
