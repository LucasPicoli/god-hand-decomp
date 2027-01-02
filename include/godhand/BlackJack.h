/* include/godhand/BlackJack.h - the casino blackjack table.
 *
 * BlackJack is one object of 0x1836 bytes. Its first 0x1630 bytes are the
 * display: a cIDBase at 0x10 and its 45 CustomIDWork elements from 0x60
 * (BlackJackId works on them). From 0x1630 on come the game fields named
 * here: the card deck (52 objects, each with a flag word), two hands of 5
 * card slots, a small state machine (state, phase) and the bet.
 *
 * Offsets are exact. A field nobody has named yet stays as unkNNN padding.
 * Field names are ours, taken from the methods that read and write them.
 */
#ifndef GODHAND_BLACKJACK_H
#define GODHAND_BLACKJACK_H

#include "godhand/cIDBase.h"
#include "godhand/CustomIDWork.h"
#include "godhand/cVecType.h"

#define BLACKJACK_ELEM_NUM   45     /* CustomIDWork elements of the display */
#define BLACKJACK_ELEM_NUMBER 2     /* the element that shows the bet or the payout */
#define BLACKJACK_DECK_NUM   52
#define BLACKJACK_HAND_NUM   5      /* card slots per hand */
#define BLACKJACK_SUIT_NUM   4
#define BLACKJACK_RANK_NUM   13
#define BLACKJACK_CARD_FACE_DOWN 0x2   /* BlackJackCardObj.flags */
#define BLACKJACK_CARD_NONE      0x34  /* cardIdA/B entry for an empty slot */

/* flags word at +0x1800 */
#define BLACKJACK_FLAG_SETUP     0x1    /* phase 0 ran once */
#define BLACKJACK_FLAG_CAN_BET   0x4    /* gold >= bet after the deal (0x1D23F0) */
#define BLACKJACK_FLAG_BET_STEP  0x8    /* bet was changed this frame */

/* states at +0x1804 */
enum {
    BLACKJACK_STATE_BET = 1,
    BLACKJACK_STATE_DEAL = 2
};

#define DEAL_FRAMES   20    /* timer of each step of a deal */

/* Hand totals: the last ace counts 10 more when that doesn't go over 21. */
#define BJ_ACE_EXTRA  10
#define BJ_BUST       21

/* One g++ 2.x virtual table entry: `this` adjust, then the function. */
typedef struct BlackJackVtEnt {
    short delta;
    short index;
    void (*pfn)(void *self, float *pos);
} BlackJackVtEnt;

/* The cOmTrump object behind one card. Only the fields BlackJack touches. */
typedef struct BlackJackCardObj {
    char unk000[0xF0];
    float *pos;                         /* 0x0F0 -> x of the card position */
    char unk0F4[0x10];
    float heading;                      /* 0x104 the card's turn: 0 face up, pi face down */
    char unk108[8];
    float scale[3];                     /* 0x110 */
    char unk11C[0xF8];
    BlackJackVtEnt *vtbl;               /* 0x214 g++ 2.x vtable pointer */
    char unk218[0x38];
    unsigned int flags;                 /* 0x250 bit 1 = card is face down */
    char unk254[0x600 - 0x254];
    int suit;                           /* 0x600 0..3 */
    int rank;                           /* 0x604 0 = ace .. 12 = king */
} BlackJackCardObj;

typedef struct BlackJackCard {
    BlackJackCardObj *obj;              /* 0x0 cOmTrump object */
    /* 0x4 bit 0 = still in the deck (func_001DBE18 draws one and clears it), bit 1 = on
     * screen (Poker's draw stage keeps those), bit 3 = face up, bit 4 = turning. int:
     * retail clears bits with a sign-extended mask (addiu -9 at 0x1D6F04, -2 at
     * 0x1DBE80); 64-bit tests read it through (unsigned int) for retail's lwu. */
    int flags;
} BlackJackCard;                        /* 0x8 */

typedef struct BlackJack {
    char unk0000[0x10];
    cIDBaseObj id;                      /* 0x0010 the elements' display */
    char unk0058[0x60 - 0x10 - sizeof(cIDBaseObj)];
    CustomIDWork elem[BLACKJACK_ELEM_NUM]; /* 0x0060 */
    char unk162C[0x1630 - 0x162C];
    int level;                          /* 0x1630 table level, 0..3 */
    BlackJackCard deck[BLACKJACK_DECK_NUM]; /* 0x1634 */
    BlackJackCard *handA[BLACKJACK_HAND_NUM];  /* 0x17D4 */
    BlackJackCard *handB[BLACKJACK_HAND_NUM];  /* 0x17E8 */
    unsigned short dealSlot;            /* 0x17FC hand slot being dealt */
    unsigned short dealSlotB;           /* 0x17FE hand B slot being dealt */
    int flags;                          /* 0x1800 BLACKJACK_FLAG_* */
    int state;                          /* 0x1804 */
    int phase;                          /* 0x1808 step inside the state */
    int timer;                          /* 0x180C frames left in the current step */
    int betMax;                         /* 0x1810 top bet for this level */
    int bet;                            /* 0x1814 */
    int payout;                         /* 0x1818 winnings being paid out, in gold */
    struct cCamera *camera;             /* 0x181C the table camera, the camera manager's subScr */
    char unk1820[2];
    short cardIdA[BLACKJACK_HAND_NUM];  /* 0x1822 card ids dealt to hand A */
    short cardIdB[BLACKJACK_HAND_NUM];  /* 0x182C card ids dealt to hand B */
} BlackJack;                            /* 0x1836 */

typedef char BlackJack_level_check[((int)&((BlackJack *)0)->level == 0x1630) ? 1 : -1];

extern int D_0042AFE0[BLACKJACK_SUIT_NUM];

/* Set the number the bet element (BLACKJACK_ELEM_NUMBER) shows. */
void CustomIDWork_SetNumber_1D5760(BlackJack *self, int number);

/* Turns the card face up (heading 0, bit 3), or with animate set starts the turn (bit 4); nothing while either bit is set. */
void func_001D6DD0(BlackJackCard *card, int animate);
/* Turns a face-up card face down (heading pi, clears bit 3), or with animate set marks it turning (bit 4); nothing unless bit 3 is set and bit 4 clear. */
void func_001D6EC8(BlackJackCard *card, int animate);

/* The slot positions of hands A and B; func_001D4B78 writes six entries of each. */
extern cVec D_005680F0[];
extern cVec D_00568080[];

/* The parameter types are the definitions'. */
struct PanelHost;                                       /* 001a7940.c */
void func_001D45A0(char *a0, int *a1, unsigned short a2);    /* *a1 = the card's address */
void func_001D0C98(unsigned char *a0, int a1);          /* a BlackJackCard: turn it face up */
void func_001D0D90(int a0, int a1);                     /* a BlackJackCard: turn it face down */
void func_001D5C38(char *p, unsigned short mode);
void func_001D5D20(char *p, unsigned short mode);
void IdPanel_setSlideState(char *p, unsigned short mode);
void PanelWork_setMode(char *self, int mode);
void PanelHost_slideSidePanel(struct PanelHost *self, unsigned short mode);
void BlackJack_slidePanel(BlackJack *self, unsigned short mode);
void func_001D61C0(void *a0, int a1);
int func_001D48B0(char *p);                             /* hand A is a blackjack */

#endif
