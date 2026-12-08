/* sn-2.95.3-136 matched TU. */
#include "godhand/Poker.h"

/* Four of a kind: when the first or second rank group has four cards, mark
 * the four cards of that rank and return 1; otherwise return 0. */
__attribute__((section(".text.func_001DC4C0")))
int func_001DC4C0(Poker *self)
{
    unsigned short x[POKER_HAND_NUM];
    unsigned short y[POKER_HAND_NUM];
    unsigned short n;
    int i;
    int k;

    Poker_groupRanks(self, &x[0], &y[0], &x[1], &y[1], &x[2], &y[2], &x[3], &y[3], &x[4], &y[4]);
    if (y[0] == 4 || y[1] == 4) {
        for (i = 0; i < POKER_HAND_NUM - 1; i++) {
            int l;

            for (l = 0; l < POKER_HAND_NUM; l++)
                self->hand[l]->flags &= ~POKER_HAND_F_MARK;
            n = 0;
            for (k = i + 1; k < POKER_HAND_NUM; k++) {
                if (self->hand[i]->obj->rank == self->hand[k]->obj->rank) {
                    n++;
                    self->hand[i]->flags |= POKER_HAND_F_MARK;
                    self->hand[k]->flags |= POKER_HAND_F_MARK;
                }
            }
            if (n == 3)
                break;
        }
        return 1;
    }
    return 0;
}
