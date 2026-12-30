/* ee-2.9-991111 matched TU. */
#include "godhand/sceMpeg.h"

/* Mark every reference frame as not decoded. */
__attribute__((section(".text.sceMpegClearRefBuff")))
int sceMpegClearRefBuff(sceMpeg *mp)
{
    MpegDec *dec = mp->sys;

    if (dec->fwdFrame != 0)
        dec->fwdFrame->decoded = 0;
    if (dec->fwdTop != 0)
        dec->fwdTop->decoded = 0;
    if (dec->fwdBot != 0)
        dec->fwdBot->decoded = 0;
    if (dec->bwdFrame != 0)
        dec->bwdFrame->decoded = 0;
    if (dec->bwdTop != 0)
        dec->bwdTop->decoded = 0;
    if (dec->bwdBot != 0)
        dec->bwdBot->decoded = 0;
    return 1;
}
