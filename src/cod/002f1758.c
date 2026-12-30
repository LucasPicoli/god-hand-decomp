/* sn-2.95.3-136 matched TU. */
#include "godhand/lensFlare.h"
#include "godhand/gameWork.h"
#include "godhand/gsPacket.h"
#include "godhand/gsStoreImage.h"
#include "godhand/newlibString.h"

/* Lens flare occlusion. Clears D_0061B670 and D_003C3BB0. When the flare's screen position is on
 * screen with z above 0, reads back a row of the Z buffer around it, brightens the flare (at most
 * 1.0) and sets D_003C3BB0 while its centre is visible, then dims it for each covered sample. The
 * bounds test on x - k, not x + k, is retail's (0x2F1A00). Always leaves the z at -1. */
__attribute__((section(".text.func_002F1758")))
void func_002F1758(void)
{
    sceGsStoreImage gs;
    FlareTaps taps;
    int visible = 0;
    int x, y, skip, center, n, i, k, d, ok;
    u_int imr;

    D_0061B670 = 0;
    D_003C3BB0 = 0;
    if (D_0061B660.x > 1.0f && D_0061B660.x < 511.0f && D_0061B660.y > 1.0f
        && D_0061B660.y < 447.0f && D_0061B660.z > 0.0f) {
        taps = D_0044EC60;
        x = (int)(D_0061B660.x - 16.0f);
        if (x < 0)
            skip = -x;
        else
            skip = 0;
        if (x > 0x1F0)
            skip = x - 0x1F0;
        if (x < 0)
            x = 0;
        if (x > 0x200)
            x = 0x200;
        y = (int)D_0061B660.y;
        if (y < 0)
            y = 0;
        if (y > 0x1C0)
            y = 0x1C0;
        /* retail loads the 8 in the memset call's delay slot and subtracts after it (0x2F18C4) */
        center = 8;
        func_003A52F0(D_0061B680, 0, 0x20);
        center -= skip;
        sceGsSetDefStoreImage(&gs, 0x1F00, D_003C1180 / 64, 0x3A, x, y, 16 - skip, 1);
        FlushCache(0);
        imr = func_00396008(Tramp_GsGetIMR_3964A0() | 0x400);
        ok = sceGsExecStoreImage(&gs, (u_long128 *)D_0061B680);
        func_00396008(imr);
        if (ok != -1) {
            if (D_0061B672 >= D_0061B680[center]) {
                D_003C3BB0 = 1;
                visible = 1;
                D_003C3BB4 += 0.2f;
                if (D_003C3BB4 > 1.0f)
                    D_003C3BB4 = 1.0f;
            }
            if (visible) {
                n = D_0061B674;
                if (n > 6)
                    n = 6;
                for (i = 0; i < n; i++) {
                    k = taps.d[i] + center;
                    d = x - k;
                    if (d >= 0) {
                        if (d <= 0x200 && D_0061B680[k] > D_0061B660.z)
                            D_003C3BB4 -= 0.02f;
                    }
                }
            }
        }
    }
    D_0061B660.z = -1.0f;
}
