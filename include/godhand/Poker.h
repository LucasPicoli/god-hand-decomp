/* include/godhand/Poker.h - the casino poker table.
 *
 * Poker is one object of about 0x3040 bytes. Its layout is the same idea as
 * BlackJack (see BlackJack.h): display entries first (a cIDBase at 0x10 and
 * its CustomIDWork elements from 0x60), then the card deck of
 * 52 objects with one flag word each, a hand of 5 card slots, the state
 * machine fields and the bet. Offsets are exact; unnamed fields stay as
 * unkNNN padding.
 */
#ifndef GODHAND_POKER_H
#define GODHAND_POKER_H

#include "godhand/BlackJack.h"   /* BlackJackCard, BlackJackCardObj, BlackJackVtEnt */
#include "godhand/cVecType.h"

#define POKER_ELEM_NUM   0x4D   /* CustomIDWork elements of the display */
#define POKER_DECK_NUM   52
#define POKER_HAND_NUM   5
#define POKER_SUIT_NUM   4
#define POKER_RANK_NUM   13
#define POKER_CARD_NONE  0x34
#define POKER_CARD_RESET 0x9    /* BlackJackCard.flags of every card after a deck reset */

typedef struct Poker {
    char unk0000[0x10];
    cIDBaseObj id;                      /* 0x0010 the elements' display */
    char unk0058[0x60 - 0x10 - sizeof(cIDBaseObj)];
    CustomIDWork elem[POKER_ELEM_NUM];  /* 0x0060 */
    char unk25AC[0x2E60 - 0x25AC];
    int level;                          /* 0x2E60 table level, 0..3 */
    BlackJackCard deck[POKER_DECK_NUM]; /* 0x2E64 */
    BlackJackCard *hand[POKER_HAND_NUM]; /* 0x3004 */
    char node[8];                       /* 0x3018 display node, set up by Obj0000_Init_Fields_00_04 */
    int flags;                          /* 0x3020 */
    unsigned char state;                /* 0x3024 */
    unsigned char phase;                /* 0x3025 step inside the state */
    char unk3026[2];
    int timer;                          /* 0x3028 frames left in the current step */
    int unk302C;                        /* 0x302C */
    int betMax;                         /* 0x3030 top bet for this level */
    int bet;                            /* 0x3034 */
    int payout;                         /* 0x3038 */
    int unk303C;                        /* 0x303C */
    int choice;                         /* 0x3040 0 or 1 on the two-choice panel */
    unsigned char cursorOn;             /* 0x3044 1 while the choice is 0 */
    unsigned char unk3045;              /* 0x3045 cleared when the panels slide in */
    char unk3046[2];
    int unk3048;                        /* 0x3048 */
    int unk304C;                        /* 0x304C */
    char unk3050;                       /* 0x3050 */
    char unk3051;
    short cardId[POKER_HAND_NUM];       /* 0x3052 card ids, POKER_CARD_NONE = empty slot */
} Poker;                                /* 0x305C */

typedef char Poker_level_check[((int)&((Poker *)0)->level == 0x2E60) ? 1 : -1];

/* The table's UI record (a PanelObj) sits at 0x25B0 and is not typed in Poker yet. */
#define POKER_UI(self)  ((char *)(self) + 0x25B0)

/* Build the display: set up the cIDBase and its elements, hide element 0 and
 * zero the shown numbers. */
void func_001DD0D8(Poker *p);

/* Sorted rank patterns of the nine non-royal straights (A-5 .. 9-K). */
typedef struct PokerStraightTbl {
    int rank[9][POKER_HAND_NUM];
} PokerStraightTbl;                     /* 0xB4 */

extern PokerStraightTbl D_0042B418;

/* Sorted rank patterns of all ten straights (A-5 .. 10-A). */
typedef struct PokerStraightTbl10 {
    int rank[10][POKER_HAND_NUM];
} PokerStraightTbl10;                   /* 0xC8 */

extern PokerStraightTbl10 D_0042B4D0;

/* Card positions, set up by func_001DCEF0: the origin, the deck, the five hand slots and the two-card row. */
extern cVec D_00568150;
extern cVec D_00568160;
extern cVec D_00568170[POKER_HAND_NUM];
extern cVec D_005681C0[2];

#define POKER_HAND_F_MARK   0x4         /* BlackJackCard.flags: card belongs to the scored group */

/* The hand-ranking helpers (0x1DBF18..0x1DCDA8). Each test marks the cards
 * it scores with POKER_HAND_F_MARK. */

/* Count the hand's cards of each suit into the four outputs (a card of any other suit
 * counts as suit 0). */
void func_001DBF18(Poker *work, unsigned short *nSuit0, unsigned short *nSuit1,
                   unsigned short *nSuit2, unsigned short *nSuit3);
/* The hand's (rank, count) pairs, sorted by rank; repeated ranks read 14, count 0. */
void Poker_groupRanks(Poker *work, unsigned short *rank0, unsigned short *num0,
                      unsigned short *rank1, unsigned short *num1,
                      unsigned short *rank2, unsigned short *num2,
                      unsigned short *rank3, unsigned short *num3,
                      unsigned short *rank4, unsigned short *num4);
int PartHolder_markIfSequence(Poker *self);
int func_001DC2B8(Poker *work);
int func_001DC4C0(Poker *self);
int SlotObj_markIfBothKinds(Poker *self);
int PartHolder_markIfFound(Poker *self);
int func_001DC798(Poker *work);
int func_001DC980(Poker *self);
int func_001DCAD8(Poker *self);
int func_001DCC30(Poker *self);

/* PartHolder_classify's result, best hand first. */
enum PokerHand {
    POKER_ROYAL_FLUSH,                  /* PartHolder_markIfSequence */
    POKER_STRAIGHT_FLUSH,               /* func_001DC2B8 */
    POKER_FOUR_KIND,                    /* func_001DC4C0 */
    POKER_FULL_HOUSE,                   /* SlotObj_markIfBothKinds */
    POKER_FLUSH,                        /* PartHolder_markIfFound */
    POKER_STRAIGHT,                     /* func_001DC798 */
    POKER_THREE_KIND,                   /* func_001DC980 */
    POKER_TWO_PAIR,                     /* func_001DCAD8 */
    POKER_ONE_PAIR,                     /* func_001DCC30 */
    POKER_NO_HAND
};

/* The hand's PokerHand: the first test above that accepts it, best first. */
int PartHolder_classify(Poker *self);

extern int D_0042B270[POKER_SUIT_NUM];

#define POKER_DEAL_FRAMES 10
#define POKER_THROW_FRAMES 15          /* frames the thrown-away cards take to leave */

static __inline__ void Poker_placeCard(BlackJackCardObj *obj, cVec *pos)
{
    obj->vtbl[14].pfn((char *)obj + obj->vtbl[14].delta, &pos->x);
}

static __inline__ void Poker_moveCard(Poker *self, int i)
{
    float t = (POKER_DEAL_FRAMES - (float)self->unk302C) / POKER_DEAL_FRAMES;
    float x = t * (D_00568170[i].x - D_00568160.x) + D_00568160.x;
    float y = t * (D_00568170[i].y - D_00568160.y) + D_00568160.y;
    self->hand[i]->obj->pos[0] = x;
    self->hand[i]->obj->pos[1] = y;
}

static __inline__ unsigned char Poker_tick(int *timer)
{
    if (*timer == 0) {
        return 1;
    }
    *timer = *timer - 1;
    return 0;
}

/* Set the display's draw mode (cIDBaseObj.mode at 0x56; the definition still takes the table as char *). */
void SetField_56_1DEBE8(char *a0, int a1);
/* Put all 52 cards back in the deck face down and empty the hand. */
void Poker_resetDeck(Poker *self);
/* Draw a random card still in the deck into *slot and mark it taken. */
void func_001DBE18(Poker *self, BlackJackCard **slot);
/* The deal, draw and win stages of the table's state machine. */
void func_001D8480(Poker *self);
void func_001D94D0(Poker *self);
void func_001DAEC0(Poker *self);

#endif
