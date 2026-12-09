/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/Poker.h"

extern void func_001DE858(void *self, unsigned char n);

/* Score the hand into unk3048 and show it. Two pair or better (below POKER_ONE_PAIR) switches
 * the music and goes to state 9; anything less starts BGM event 0x28 and goes to state 10. */
__attribute__((section(".text.func_001D9CA0")))
void func_001D9CA0(Poker *self)
{
    int n;
    n = PartHolder_classify(self);
    self->unk3048 = n;
    if (n < POKER_ONE_PAIR) {
        func_001DE858(self, self->unk3048);
        if (self->unk3048 < POKER_ONE_PAIR) {
            cSnd_SetBgmState(&D_005FEE00, 2);
            self->state = 9;
            self->phase = 0;
            return;
        }
    }
    cSnd_BgmEventStart(&D_005FEE00, 0x28, 0, 0);
    self->state = 10;
    self->phase = 0;
}
