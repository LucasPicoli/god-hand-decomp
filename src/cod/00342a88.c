/* cygnus-2.96 matched TU. */
#include "godhand/adxPly.h"

__attribute__((section(".text.MWADX_GetStat")))
int MWADX_GetStat(AdxPly *adxt) {
    switch (GuardedCall_00329FD0_329F98(adxt)) {
    case 0:
        return 0;
    case 1:
    case 2:
        return 1;
    case 3:
    case 4:
        return 2;
    case 5:
        return 3;
    case 6:
        break;
    }
    return 4;
}
