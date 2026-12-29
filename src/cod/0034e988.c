/* cygnus-2.96 matched TU. */
#include "godhand/mwsfd.h"

__attribute__((section(".text.sfmps_GetSupSj")))
SfdBufCh *sfmps_GetSupSj(SftimHn *hn)
{
    return &hn->track[hn->ch.sj].buf;
}
