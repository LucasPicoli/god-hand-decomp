/* cygnus-2.96 matched TU. */
#include "godhand/sfmpvDec.h"

__attribute__((section(".text.sfmpv_Concat")))
int sfmpv_Concat(SftimHn *hn, SjObj *sj)
{
    if (sfmpv_ConcatSub(hn) == -1)
        return -1;
    sfmpv_DiscardSec(hn, sj);
    return 0;
}
