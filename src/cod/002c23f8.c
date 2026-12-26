/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/cSceAtManager.h"

__attribute__((section(".text.func_00374AE0")))
int func_00374AE0(int index) {
    int offset = ((index << 16) >> 14);
    int *table = (int *)&D_003F2160;
    int *ptr = (int *)((char *)table + offset);
    return *ptr;
}

__attribute__((section(".text.func_002C23F8")))
int func_002C23F8(cSceAtUnit *unit) {
    D_005FEA60.type7Pos = unit->pos;
    D_005FEA60.type7Data = unit->typeData;
    return 0;
}
