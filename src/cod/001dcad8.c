/* sn-2.95.3-136 matched TU. */
#include "godhand/Poker.h"

/* Two pair: when two rank groups have two cards, mark every card except the one whose rank
 * matches no other card, and return 1; otherwise return 0. */
__attribute__((section(".text.func_001DCAD8")))
int func_001DCAD8(Poker *self)
{
    unsigned short x[8];
    unsigned short y[8];
    unsigned short n;
    signed char odd;
    int i;
    int j;
    int k;

    Poker_groupRanks(self, &x[0], &y[0], &x[1], &y[1], &x[2], &y[2], &x[3], &y[3], &x[4], &y[4]);
    n = 0;
    for (j = 0; j < POKER_HAND_NUM; j++) {
        if (y[j] == 2)
            n++;
    }
    if (n != 2)
        return 0;
    for (i = 0; i < POKER_HAND_NUM; i++) {
        odd = i;
        k = 0;
        do {
            if (i != k && self->hand[i]->obj->rank == self->hand[k]->obj->rank) {
                odd = -1;
                break;
            }
        } while (++k < POKER_HAND_NUM);
        if (odd != -1) {
            int l;

            for (l = 0; l < POKER_HAND_NUM; l++) {
                if (odd == l)
                    self->hand[l]->flags &= ~POKER_HAND_F_MARK;
                else
                    self->hand[l]->flags |= POKER_HAND_F_MARK;
            }
        }
    }
    return 1;
}
