/* sn-2.95.3-136 matched TU. */
#include "godhand/cSceAtManager.h"

/* ang brought into -pi..pi by taking off or adding whole turns. self is not read. */
__attribute__((section(".text.func_002C31D0")))
float func_002C31D0(cSceAtManager *self, float ang)
{
    if (ang >= 3.1415927f) {
        do {
            ang -= 6.2831855f;
        } while (ang >= 3.1415927f);
    } else if (ang < -3.1415927f) {
        do {
            ang += 6.2831855f;
        } while (ang < -3.1415927f);
    }
    return ang;
}
