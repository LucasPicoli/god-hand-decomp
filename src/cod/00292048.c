/* sn-2.95.3-136 matched TU. */

#include "godhand/cEmManage.h"

__attribute__((section(".text.func_00292048")))
int func_00292048(cEmManage *self, int request)
{
    int b;
    if (request < 0x900) {
        return request;
    }
    if (request < 0x940) {
        return ITEM_GOD_REEL;
    }
    b = request < 0xB00;
    if (request < 0xA00) {
        switch (request) {
        case ITEM_STANDIN_EM: return ITEM_STANDIN_EM;
        case 0x9C2: return ITEM_GOLD_BOX;
        }
        return request;
    }
    if (b) return ITEM_SKILL;
    return ITEM_RANDOM;
}
