/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

__attribute__((section(".text.sfhds_CopyFhd")))
void sfhds_CopyFhd(SfdHdInf *dst, SfdHdInf *src) { *dst = *src; }
