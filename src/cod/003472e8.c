/* cygnus-2.96 matched TU. */

#include "godhand/Sfd.h"
#include "godhand/mwsfd.h"
extern int SFCON_IsSystemEndcodeSkip(void *h);

__attribute__((section(".text.MWSFTAG_IsUseAinfSj")))
int MWSFTAG_IsUseAinfSj(MwsfdCrePrm *h)
{
    int ret;

    if (h->unk20 != 0) {
        ret = 0;
        if (h->unk20 != 0x101) goto out;
    }
    ret = 1;
out:
    return ret;
}

__attribute__((section(".text.sfmps_IsEffectiveEndcode")))
int sfmps_IsEffectiveEndcode(void *h, int code)
{
    if (code != 0x80000) return 0;
    if (SFCON_IsEndcodeSkip(h) || SFCON_IsSystemEndcodeSkip(h)) return 0;
    return 1;
}

__attribute__((section(".text.sfmpv_IsPrepEnd")))
int sfmpv_IsPrepEnd(void *h)
{
    if (func_003554E8(h) || (sfmpv_IsPrepFrmEnough(h) && sfmpv_IsVbvEnough(h))) return 1;
    return 0;
}
