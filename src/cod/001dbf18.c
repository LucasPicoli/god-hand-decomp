/* sn-2.95.3-136 matched TU. */
#include "godhand/Poker.h"

/* Count the hand's cards of each suit (a card of any other suit counts as suit 0). */
__attribute__((section(".text.func_001DBF18")))
void func_001DBF18(Poker *work, unsigned short *nSuit0, unsigned short *nSuit1,
                   unsigned short *nSuit2, unsigned short *nSuit3)
{
    int i;

    *nSuit0 = 0;
    *nSuit1 = 0;
    *nSuit2 = 0;
    *nSuit3 = 0;
    for (i = 0; i < 5; i++) {
        switch (work->hand[i]->obj->suit) {
        case 0:
        default:
            (*nSuit0)++;
            break;
        case 1:
            (*nSuit1)++;
            break;
        case 2:
            (*nSuit2)++;
            break;
        case 3:
            (*nSuit3)++;
            break;
        }
    }
}

/* Straight flush: when all five cards share a suit and the sorted ranks are one of the nine
 * non-royal straights, mark all five and return 1; otherwise return 0. */
__attribute__((section(".text.func_001DC2B8")))
int func_001DC2B8(Poker *work)
{
    unsigned short rank[5];
    unsigned short num[5];
    unsigned short nSuit[4];
    PokerStraightTbl tbl;
    int i;
    int k;

    Poker_groupRanks(work, &rank[0], &num[0], &rank[1], &num[1], &rank[2], &num[2],
                     &rank[3], &num[3], &rank[4], &num[4]);
    func_001DBF18(work, &nSuit[0], &nSuit[1], &nSuit[2], &nSuit[3]);
    if (nSuit[0] != POKER_HAND_NUM && nSuit[1] != POKER_HAND_NUM &&
        nSuit[2] != POKER_HAND_NUM && nSuit[3] != POKER_HAND_NUM) {
        return 0;
    }
    tbl = D_0042B418;
    for (k = 0; k < 9; k++) {
        if (rank[0] == tbl.rank[k][0] && rank[1] == tbl.rank[k][1] &&
            rank[2] == tbl.rank[k][2] && rank[3] == tbl.rank[k][3] &&
            rank[4] == tbl.rank[k][4]) {
            for (i = 0; i < POKER_HAND_NUM; i++) {
                work->hand[i]->flags |= POKER_HAND_F_MARK;
            }
            return 1;
        }
    }
    return 0;
}
