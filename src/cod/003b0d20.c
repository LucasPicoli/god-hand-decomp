/* ee-2.9-991111 matched TU. */

/* ee-2.9-991111 */
#include "godhand/sync.h"
#include "godhand/eeKernel.h"

__attribute__((section(".text._DelayThreadHandler")))
int _DelayThreadHandler(int a0, int a1, int a2, int semid)
{
    iSignalSema(semid);
    GH_SYNC();
    GH_EI();
    return 0;
}
