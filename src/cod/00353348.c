/* cygnus-2.96 matched TU. */

#include "godhand/sftim.h"

/* 1 when the play status admits the request: status 3 only request 3, status 2 requests 2 and 3. */
__attribute__((section(".text.sfmpv_IsDefect")))
int sfmpv_IsDefect(SftimHn *hn, int req)
{
    unsigned int stat = hn->mpv.work->f74;
    int ok = 0;

    switch (stat) {
    case 2:
        if ((unsigned int)(req - 2) < 2)
            ok = 1;
        break;
    case 3:
        ok = (req == stat);
        break;
    case 4:     /* no arm of its own; the label makes gcc root the case tree at 3 as retail does */
        break;
    }
    return ok;
}
