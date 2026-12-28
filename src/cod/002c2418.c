/* sn-2.95.3-136 matched TU. */
#include "godhand/cSceAtManager.h"

__attribute__((section(".text.func_002C2418")))
int func_002C2418(cSceAtUnit *unit, int flags) {
    if (D_005FEA60.type8Pos == 0) {
        if (flags & 0x10) {
            D_005FEA60.type8Pos = unit->pos;
            D_005FEA60.hitKind = unit->typeData[0];
        } else if (flags & 0x20) {
            D_005FEA60.hitKind = unit->typeData[1];
        } else {
            D_005FEA60.type8Pos = unit->pos;
        }
    }
    return 0;
}
