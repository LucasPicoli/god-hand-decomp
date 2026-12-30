#include "godhand/adxPly.h"

__attribute__((section(".text.func_00374170")))
int func_00374170(int *p)
{
    if (*p == 0)
        return 0;
    /* (AdxPly *): *p is the ADX player, held as an int */
    return GuardedCall_00329FD0_329F98((AdxPly *)*p);
}
