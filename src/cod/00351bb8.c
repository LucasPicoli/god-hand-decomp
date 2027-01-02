/* cygnus-2.96 matched TU. */
#include "godhand/sfmpvDec.h"

__attribute__((section(".text.sfmpv_IsTerm")))
int sfmpv_IsTerm(SftimHn *hn, int size, int delim)
{
    if (delim == 0x80) return 1;
    if (size < 5) {
        if (sfmpv_GetTermSrc(hn) == 1) return 1;
    }
    return 0;
}
