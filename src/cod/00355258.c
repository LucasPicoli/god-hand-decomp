/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

/* The record that inf is a member of; the casts step back from the member. */
__attribute__((section(".text.func_00355258")))
SfdVfrm *func_00355258(SftimHn *hn, SfdFrmInf *inf)
{
    return (SfdVfrm *)((char *)inf - (int)&((SfdVfrm *)0)->inf);
}
