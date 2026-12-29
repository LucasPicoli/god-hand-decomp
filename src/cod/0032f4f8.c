/* cygnus-2.96 matched TU. */

/* cygnus-2.96, -freorder-blocks dropped. Donor aixsjd.o AIXSJD_GetPhMediaInf. */
#include "godhand/criAix.h"

__attribute__((section(".text.AIXSJD_GetPhMediaInf")))
void AIXSJD_GetPhMediaInf(AixDmx *dmx, int phno, int *ofs, int *len)
{
    if (ofs != 0) {
        *ofs = dmx->info.phrases[phno].f00;
    }
    if (len != 0) {
        *len = dmx->info.phrases[phno].f04;
    }
}
