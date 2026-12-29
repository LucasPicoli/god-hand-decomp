/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

__attribute__((section(".text.SFMPVP_IsPscEnough")))
int SFMPVP_IsPscEnough(SftimHn *hn)
{
    SfdVibufCtl *ctl;

    if (SFMPVP_IsSceMpegUsed(hn) == 0) {
        return 1;
    }
    ctl = &hn->mpv.work->vid.ctl;
    if (ctl->flushArg == 1) {
        return 1;
    }
    if (ctl->pscNum < 3) {
        return 0;
    }
    return 1;
}
