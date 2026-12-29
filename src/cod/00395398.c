/* ee-2.9-991111 matched TU. */
#include "godhand/eetypes.h"
#include "godhand/libgraph.h"
#include "godhand/eeRegs.h"

extern sceGsGParam *GetD003F8560_395388(void);
extern void VSync(void);
extern long VSync2(void);

__attribute__((section(".text.sceGsSyncV")))
int sceGsSyncV(int mode)
{
    sceGsGParam *gp;

    gp = GetD003F8560_395388();
    if (gp->sceGsVSCfunc == 0) {
        u_long csr0;
        VSync();
        if (gp->sceGsInterMode != 1) {
            return 1;
        }
        csr0 = (GS_CSR >> 13) & 1;
        return (int)csr0;
    } else {
        long csr1;
        csr1 = (VSync2() >> 13) & 1;
        if (gp->sceGsInterMode != 1) {
            return 1;
        }
        return (int)csr1;
    }
}
