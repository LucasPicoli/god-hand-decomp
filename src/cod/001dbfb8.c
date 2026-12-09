/* sn-2.95.3-136 matched TU. */
#include "godhand/Poker.h"

/* Read through a helper: retail loads each rank with lw. A direct
 * obj->rank read narrows to lhu (5 words differ, of 124), and an int
 * local gives 122 for 124 instructions. */
static __inline__ int BlackJackCardObj_getRank(BlackJackCardObj *obj)
{
    return obj->rank;
}

/* Counts duplicate ranks in the five-card poker hand, marks duplicates with
 * sentinel 14 (count 0), sorts the (rank, count) pairs by ascending rank, and
 * writes them to the five output pairs. */
__attribute__((section(".text.Poker_groupRanks")))
void Poker_groupRanks(Poker *work, unsigned short *rank0, unsigned short *num0,
                      unsigned short *rank1, unsigned short *num1,
                      unsigned short *rank2, unsigned short *num2,
                      unsigned short *rank3, unsigned short *num3,
                      unsigned short *rank4, unsigned short *num4)
{
    unsigned short rank[5];
    unsigned short num[5];
    unsigned short tmp[2];      /* the swap temporaries: retail keeps them in
                                 * memory (sh/lhu at sp+0x20 and sp+0x22,
                                 * 0x1DC0FC, 0x1DC114); two scalars give
                                 * 120 for 124 instructions */
    int i;
    int j;
    int k;
    int m;

    rank[0] = BlackJackCardObj_getRank(work->hand[0]->obj);
    rank[1] = BlackJackCardObj_getRank(work->hand[1]->obj);
    rank[2] = BlackJackCardObj_getRank(work->hand[2]->obj);
    rank[3] = BlackJackCardObj_getRank(work->hand[3]->obj);
    rank[4] = BlackJackCardObj_getRank(work->hand[4]->obj);
    num[0] = 1;
    num[1] = 1;
    num[2] = 1;
    num[3] = 1;
    num[4] = 1;

    for (k = 0; k < 4; k++) {
        for (m = k + 1; m < 5; m++) {
            if (rank[k] != 14 && rank[k] == rank[m]) {
                num[k]++;
                rank[m] = 14;
                num[m]--;
            }
        }
    }

    for (i = 0; i < 4; i++) {
        for (j = i + 1; j < 5; j++) {
            if (rank[j] < rank[i]) {
                tmp[0] = rank[j];
                rank[j] = rank[i];
                rank[i] = tmp[0];
                tmp[1] = num[j];
                num[j] = num[i];
                num[i] = tmp[1];
            }
        }
    }

    *rank0 = rank[0];
    *rank1 = rank[1];
    *rank2 = rank[2];
    *rank3 = rank[3];
    *rank4 = rank[4];
    *num0 = num[0];
    *num1 = num[1];
    *num2 = num[2];
    *num3 = num[3];
    *num4 = num[4];
}
