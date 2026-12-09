/* sn-2.95.3-136 matched TU. */
#include "godhand/Poker.h"

/* Three of a kind: when a rank group has three cards, mark the first card with two matches
 * of its rank and those matches, and return 1; otherwise return 0. */
__attribute__((section(".text.func_001DC980")))
int func_001DC980(Poker *self)
{
    unsigned short x[8];
    unsigned short y[8];
    unsigned short n;
    int i;
    int j;
    int k;

    Poker_groupRanks(self, &x[0], &y[0], &x[1], &y[1], &x[2], &y[2], &x[3], &y[3], &x[4], &y[4]);
    for (j = 0; j < POKER_HAND_NUM; j++) {
        if (y[j] == 3) {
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
                if (n == 2)
                    break;
            }
            return 1;
        }
    }
    return 0;
}
