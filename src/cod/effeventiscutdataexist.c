/* EffEventIsCutDataExist — whether the effect system has data for event cut
 * effect id (EFFKIND_EVENT, counted from 1 there).  sn-2.95.3-136. */

#include "godhand/espSys.h"

__attribute__((section(".text.EffEventIsCutDataExist")))
int EffEventIsCutDataExist(unsigned int id) {
    return func_00306030(D_007419A0, EFFKIND_EVENT, id + 1) != 0;
}
