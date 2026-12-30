/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/libpad.h"
#include "godhand/sif.h"

__attribute__((section(".text.scePadInit2")))
int scePadInit2(void)
{
    int i;
    int intr;
    for (i = 0; i < 4; i++) {
        D_0077C110[0][i].open = 0;
        D_0077C110[0][i].unk18 = 0;
        D_0077C110[0][i].unk14 = 0;
        D_0077C110[1][i].open = 0;
        D_0077C110[1][i].unk18 = 0;
        D_0077C110[1][i].unk14 = 0;
    }
    ((PadSifInit *)&D_0077C300)->cmd = 0x10;
    ((PadSifInit *)&D_0077C300)->data = 0;
    ((PadSifInit *)&D_0077C300)->c = D_003F85D4;
    if (sceSifCallRpc((sceSifClientData *)D_0077C0C0, 1, 0, &D_0077C300, 128, &D_0077C300, 128, 0,
                      0) < 0)
        return 0;
    D_003F85D0 = 0;
    intr = DIntr();
    sceSifAddCmdHandler(0x80000019, _pad_intr_hdr, 0);
    if (intr == 1)
        EIntr();
    return D_0077C300.a;
}
