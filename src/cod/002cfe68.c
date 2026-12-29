/* sn-2.95.3-136 matched TU. */
#include "godhand/cSeData.h"
#include "godhand/globals.h"
#include "godhand/newlibStdio.h"

/* sn-2.95.3-136 matched TU. */









__attribute__((section(".text.cSeData_MakeFileName")))
void cSeData_MakeFileName(cSeData *d, int bankId, int owner, char *name) {
    switch (bankId) {
    case 3:
        func_003A6C58(name, D_0044D010, D_003C310C, owner & 0xFF);
        break;
    case 2:
        func_003A6C58(name, D_0044D018, D_003C3100[bankId], owner & 0xFFF);
        break;
    case 1:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 16:
    case 17:
    case 18:
    case 19:
        func_003A6C58(name, D_0044D010, D_003C3104, owner & 0xFF);
        break;
    case 6:
        func_003A6C58(name, D_0044D010, D_003C3118, owner & 0xFF);
        break;
    default:
        break;
    }
}
