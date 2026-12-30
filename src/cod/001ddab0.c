/* sn-2.95.3-136 matched TU. */
#include "godhand/CustomIDPanel.h"

extern CustomIDSlotTbl D_0042B5D0;

__attribute__((section(".text.func_001DDAB0")))
void func_001DDAB0(void *a0, unsigned char a1, int a2) {
    CustomIDSlotTbl buf;
    if (a1 < 5) {
        buf = D_0042B5D0;
        SetCustomIDDispOneOrAll_1DD258(a0, buf.w[a1], a2);
    }
}
