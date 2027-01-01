/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

/* Whether the vblank handler should advance tim->takeOffTime: once it has started, and only while
 * the handle is in phase 4. */
__attribute__((section(".text.sftim_IsVbinStIncre")))
int sftim_IsVbinStIncre(SftimHn *hn, SftimWork *tim)
{
    if (tim->takeOffTime == -1) {
        return 0;
    }
    return hn->phase == 4;
}
