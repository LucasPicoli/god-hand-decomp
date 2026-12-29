/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/eeRegs.h"

extern void func_003B1F28(char *fmt);




__attribute__((section(".text.sceGsExecLoadImage")))
int sceGsExecLoadImage(void *lp, void *srcaddr)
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
    D2_QWC = (int)(*(u_long *)((char *)lp + 0x50) & 0x7FFF);
    if (((u_int)srcaddr & 0x70000000) == 0x70000000) {
        D2_MADR = ((u_int)srcaddr & 0xFFFFFFF) | 0x80000000;
    } else {
        D2_MADR = (u_int)srcaddr & 0xFFFFFFF;
    }
    D2_CHCR = 0x101;
    return 0;
}
