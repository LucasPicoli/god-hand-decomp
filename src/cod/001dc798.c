/* sn-2.95.3-136 matched TU. */
#include "godhand/Poker.h"

/* Straight: when the hand is not a flush and the sorted ranks are one of the ten
 * straights (A-5 .. 10-A), mark all five and return 1; otherwise return 0. */
__attribute__((section(".text.func_001DC798")))
int func_001DC798(Poker *work)
{
    unsigned short rank[5];
    unsigned short num[5];
    unsigned short nSuit[4];
    PokerStraightTbl10 tbl;
    int i;
    int k;

    Poker_groupRanks(work, &rank[0], &num[0], &rank[1], &num[1], &rank[2], &num[2],
                     &rank[3], &num[3], &rank[4], &num[4]);
    func_001DBF18(work, &nSuit[0], &nSuit[1], &nSuit[2], &nSuit[3]);
    if (nSuit[0] == POKER_HAND_NUM || nSuit[1] == POKER_HAND_NUM ||
        nSuit[2] == POKER_HAND_NUM || nSuit[3] == POKER_HAND_NUM) {
        return 0;
    }
    tbl = D_0042B4D0;
    for (k = 0; k < 10; k++) {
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
