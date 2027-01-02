/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/eeRegs.h"
#include "godhand/eeKernelFn.h"
#include "godhand/gsStoreImage.h"




__attribute__((section(".text.sceGsExecLoadImage")))
int sceGsExecLoadImage(sceGsLoadImage *lp, void *srcaddr)
{
    u_int i;

    i = 0;
    while (D2_CHCR & 0x100) {
        if (i++ > 0x1000000) {
            func_003B1F28(D_0045DD40);
            return -1;
        }
    }
    D2_QWC = 6;
    if (((u_int)lp & 0x70000000) == 0x70000000) {
        D2_MADR = ((u_int)lp & 0xFFFFFFF) | 0x80000000;
    } else {
        D2_MADR = (u_int)lp & 0xFFFFFFF;
    }
    D2_CHCR = 0x101;
    while (D2_CHCR & 0x100) {
        if (i++ > 0x1000000) {
            func_003B1F28(D_0045DD40);
            return -1;
        }
    }
    D2_QWC = lp->giftag2.NLOOP;
    if (((u_int)srcaddr & 0x70000000) == 0x70000000) {
        D2_MADR = ((u_int)srcaddr & 0xFFFFFFF) | 0x80000000;
    } else {
        D2_MADR = (u_int)srcaddr & 0xFFFFFFF;
    }
    D2_CHCR = 0x101;
    return 0;
}
