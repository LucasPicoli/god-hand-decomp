/* sn-2.95.3-136 matched TU. */
#include "godhand/Poker.h"

/* One pair: when exactly one rank group has two cards, mark that pair alone and return 1;
 * otherwise return 0. The outer loop doesn't stop at a match, so the last pair found wins. */
__attribute__((section(".text.func_001DCC30")))
int func_001DCC30(Poker *self)
{
    unsigned short x[8];
    unsigned short y[8];
    unsigned short pair[2];
    unsigned short n;
    int i;
    int j;
    int k;
    int l;

    Poker_groupRanks(self, &x[0], &y[0], &x[1], &y[1], &x[2], &y[2], &x[3], &y[3], &x[4], &y[4]);
    n = 0;
    for (j = 0; j < POKER_HAND_NUM; j++) {
        if (y[j] == 2)
            n++;
    }
    if (n != 1)
        return 0;
    for (i = 0; i < POKER_HAND_NUM - 1; i++) {
        k = i + 1;
        if (k < POKER_HAND_NUM) {
            do {
                if (self->hand[i]->obj->rank == self->hand[k]->obj->rank) {
                    pair[0] = i;
                    pair[1] = k;
                    break;
                }
            } while (++k < POKER_HAND_NUM);
        }
    }
    for (l = 0; l < POKER_HAND_NUM; l++)
        self->hand[l]->flags &= ~POKER_HAND_F_MARK;
    self->hand[pair[0]]->flags |= POKER_HAND_F_MARK;
    self->hand[pair[1]]->flags |= POKER_HAND_F_MARK;
    return 1;
}
