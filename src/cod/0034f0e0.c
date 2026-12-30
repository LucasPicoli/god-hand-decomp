/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/criSjIf.h"

/* cygnus-2.96 matched TU. */

extern int sfmps_ExecCopySj(SjObj *mps, void *dst, int len);

__attribute__((section(".text.sfmps_CopySj")))
int sfmps_CopySj(SjObj *mps, void *dst, int len)
{
    int n;

    if (mps->vt->getNumData(mps, 0) < len)
        return 0;
    n = sfmps_ExecCopySj(mps, dst, len);
    if (n == 0)
        return 0;
    len -= n;
    dst = (char *) dst + n;
    if (len > 0) {
        if (sfmps_ExecCopySj(mps, dst, len) != len)
            D_003EE2E8++;
    }
    return 1;
}
