/* sn-2.95.3-136 matched TU. */
#include "godhand/Poker.h"

__attribute__((section(".text.func_001DD1A0")))
void func_001DD1A0(Poker *self) {
    CustomIDWork *p;
    int i;

    p = self->elem;
    for (i = POKER_ELEM_NUM - 1; i >= 0; i--) {
        CustomIDWork_Main(p);
        p++;
    }
    cIDBase_move(&self->id);
}
