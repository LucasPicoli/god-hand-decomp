/* include/godhand/Slot1.h - the first slot machine.
 *
 * Slot1 is the casino slot machine game object, sibling of Slot2 (Slot2.h).
 * It runs the same state machine: `state` picks the screen, `step` walks one
 * screen through its stages, `phase` walks one stage, and `timer` counts
 * frames down. Three reels sit at 0x58, 0x160 and 0x268, 0x108 bytes each, and
 * the prize board at 0x370. The prize paid for each of the six winning lines
 * sits in prize[] at 0x3CC.
 *
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_SLOT1_H
#define GODHAND_SLOT1_H

#include "godhand/SlotUi.h"
#include "godhand/Slot2.h"

struct cGameObj;

#define SLOT1_REEL_NUM     3
#define SLOT1_BONUS_NUM    4         /* entries of bonusOdds */
#define SLOT1_LINE_NUM     6         /* winning lines, one prize each */
#define SLOT1_PAYMODE_ON   9         /* payMode while the payout runs */
#define SLOT1_MARK_ARMED   0x8000    /* markFlag, selFlag: blinking */
#define SLOT1_MARK_ON      0x4000    /* markFlag, selFlag: shown */
#define SLOT1_END_OVER     0         /* endFlag bit: the game is over (0x1E00A0) */
#define SLOT1_END_SLOW     4         /* endFlag bit: the debug menu's SLOW_MODE (0x1E3484 dsra 4) */
#define SLOT1_END_STOP0    5         /* endFlag bit: reel 0 was stopped (0x1E1278); 6 and 7 for
                                      * reels 1 and 2 (0x1E173C, 0x1E1C50) */
#define SLOT1_END_STOP1    6
#define SLOT1_END_STOP2    7
#define SLOT1_END_HALF     8         /* endFlag bit: a bonus comes once in n / 2 games, not n
                                      * (0x1E0944 dsra 8); the intro clears it */

/* One reel. Its constructor shares InitStructAndSubfields_1E8DA8 with Slot2Reel's (0x1E7E24,
 * 0x1E87A4); the record is longer. The field names are ours. */
typedef struct Slot1Reel {
    char unk00[4];
    int state;                      /* 0x04 */
    int step;                       /* 0x08 */
    int phase;                      /* 0x0C */
    char unk10[0x98];
    int rowSym[3];                  /* 0xA8 symbol on each row, judged by func_001E1D10 */
    char unkB4[0xC];
    unsigned int doneFlag;          /* 0xC0 bit 0 set, bit 1 cleared and set, bit 2 set by
                                     * func_001E7EA0 (0x1E7F78, 0x1E801C, 0x1E7FE0, 0x1E8750) */
    int wantSym[3];                 /* 0xC4 symbol asked for on each row, 9 for none */
    int banSym[9];                  /* 0xD0 symbols a row may not stop on, three per row, 9 for
                                     * none (0x1E83C8-0x1E84B4) */
    int stopSym[3];                 /* 0xF4 the symbols of the chosen stop (0x1E82F8-0x1E8310) */
    float unk100;                   /* 0x100 */
    unsigned short slipMax;         /* 0x104 symbols the reel may pass over to reach a wanted one
                                     * (0x1E8084, 0x1E80EC) */
    char unk106[2];
} Slot1Reel;                        /* 0x108 */

typedef struct Slot1 {
    char unk00[4];
    int state;                      /* 0x004 screen */
    int step;                       /* 0x008 stage inside the screen */
    int phase;                      /* 0x00C stage inside the step */
    int timer;                      /* 0x010 frames until the next stage */
    char unk14[0x14];
    int coinUnit;                   /* 0x028 gold per paid coin */
    int coinNum;                    /* 0x02C coins still to pay */
    char unk30[0x24];
    int endFlag;                    /* 0x054 SLOT1_END_* bits, by number; 0x200 = layers shown */
    Slot1Reel reel[SLOT1_REEL_NUM]; /* 0x058 */
    Slot2Panel panel;               /* 0x370 the same record as Slot2's */
    int betCost;                    /* 0x3C8 gold per bet level */
    int prize[SLOT1_LINE_NUM];      /* 0x3CC prize per winning line */
    int bonusOdds[SLOT1_BONUS_NUM]; /* 0x3E4 one in n chance of each drawn bonus */
    char unk3F4[0x400 - 0x3F4];
    int layer[0x23];                /* 0x400 scroll layer ids. The marks use [0x12] to [0x14] (one
                                     * each, Slot1_setMark), [0xC] and [0x1F] with a pair from
                                     * [0x19] on, and those D_0042B8D0 lists. The mark at 0x4A8
                                     * shows [0xC], the one at 0x4C0 [0x20] */
    unsigned short atId;            /* 0x48C scene trigger turned back on when the machine closes */
    unsigned short markSel;         /* 0x48E */
    int payMode;                    /* 0x490 set to SLOT1_PAYMODE_ON while a prize is paid out */
    unsigned short slotId;          /* 0x494 */
    char unk496[2];
    int unk498;                     /* 0x498 cleared by the constructor (0x1DFC1C) */
    unsigned short markFlag[6];     /* 0x49C SLOT1_MARK_*, and the frames since the last flip */
    unsigned short markFlag4A8;     /* 0x4A8 SLOT1_MARK_*, and the frames since the last flip */
    char unk4AA[2];
    unsigned short selFlag;         /* 0x4AC the same for the five marks of D_0042B8D0, with the
                                     * picked one in bits 11 to 13 */
    char unk4AE[2];
    struct cGameObj *objA;          /* 0x4B0 */
    struct cGameObj *objB;          /* 0x4B4 */
    int unk4B8;                     /* 0x4B8 cleared by the constructor (0x1DFC14) */
    int unk4BC;                     /* 0x4BC the same (0x1DFC18) */
    unsigned short markFlag4C0;     /* 0x4C0 like markFlag4A8; bit 11 up can hold a mark number */
    short unk4C2;                   /* 0x4C2 */
    int spinSeId;                   /* 0x4C4 sound handle of the spin */
    int seId;                       /* 0x4C8 sound handle of the payout loop */
    char unk4CC[4];
    SlotUi ui;                      /* 0x4D0 on-screen panel */
    char unkB4C[4];
    short debugRow;                 /* 0xB50 debug menu row, 0..1 */
    short debugReel;                /* 0xB52 debug menu reel result, 0..7 */
} Slot1;                            /* at least 0xB54 */

/* Fails to compile if a field drifts from the offset retail uses. */
typedef char Slot1Reel_size_check[sizeof(Slot1Reel) == 0x108 ? 1 : -1];
typedef char Slot1Reel_wantSym_check[(int)&((Slot1Reel *)0)->wantSym == 0xC4 ? 1 : -1];
typedef char Slot1Reel_stopSym_check[(int)&((Slot1Reel *)0)->stopSym == 0xF4 ? 1 : -1];
typedef char Slot1_panel_check[(int)&((Slot1 *)0)->panel == 0x370 ? 1 : -1];
typedef char Slot1_betCost_check[(int)&((Slot1 *)0)->betCost == 0x3C8 ? 1 : -1];
typedef char Slot1_bonusOdds_check[(int)&((Slot1 *)0)->bonusOdds == 0x3E4 ? 1 : -1];
typedef char Slot1_spinSeId_check[(int)&((Slot1 *)0)->spinSeId == 0x4C4 ? 1 : -1];
typedef char Slot1_prize_check[(int)&((Slot1 *)0)->prize == 0x3CC ? 1 : -1];
typedef char Slot1_payMode_check[(int)&((Slot1 *)0)->payMode == 0x490 ? 1 : -1];
typedef char Slot1_seId_check[(int)&((Slot1 *)0)->seId == 0x4C8 ? 1 : -1];
typedef char Slot1_endFlag_check[(int)&((Slot1 *)0)->endFlag == 0x54 ? 1 : -1];
typedef char Slot1_reel_check[(int)&((Slot1 *)0)->reel == 0x58 ? 1 : -1];
typedef char Slot1_atId_check[(int)&((Slot1 *)0)->atId == 0x48C ? 1 : -1];
typedef char Slot1_layer_check[(int)&((Slot1 *)0)->layer == 0x400 ? 1 : -1];
typedef char Slot1_markFlag_check[(int)&((Slot1 *)0)->markFlag == 0x49C ? 1 : -1];
typedef char Slot1_markFlag4A8_check[(int)&((Slot1 *)0)->markFlag4A8 == 0x4A8 ? 1 : -1];
typedef char Slot1_unk498_check[(int)&((Slot1 *)0)->unk498 == 0x498 ? 1 : -1];
typedef char Slot1_objA_check[(int)&((Slot1 *)0)->objA == 0x4B0 ? 1 : -1];
typedef char Slot1_markFlag4C0_check[(int)&((Slot1 *)0)->markFlag4C0 == 0x4C0 ? 1 : -1];
typedef char Slot1_selFlag_check[(int)&((Slot1 *)0)->selFlag == 0x4AC ? 1 : -1];
typedef char Slot1_unk4C2_check[(int)&((Slot1 *)0)->unk4C2 == 0x4C2 ? 1 : -1];
typedef char Slot1_ui_check[(int)&((Slot1 *)0)->ui == 0x4D0 ? 1 : -1];
typedef char Slot1_debugRow_check[(int)&((Slot1 *)0)->debugRow == 0xB50 ? 1 : -1];

/* The names the debug menu's ATARI (winning) row steps through: "OFF", "777", "TREASURE_BOX",
 * "BAR", "BELZE", "SHANNON", "ELVIS", "LITTLE_ZAKO". */
typedef struct Slot1DebugNames {
    char *name[8];
} Slot1DebugNames;

extern Slot1DebugNames D_0042B840;

/* The bonus each of the four odds draws: one each for the first three, then four to pick from
 * (0x1E09E4). */
typedef struct Slot1BonusTbl {
    int kind[7];
} Slot1BonusTbl;

extern const Slot1BonusTbl D_0042B718;

/* Bit b of a flag word; retail loads the word with lwu and shifts it with dsra (0x1E0940, 0x1E0944,
 * 0x1E0D78, 0x1E0D7C). The helper is our guess; with unsigned char as the return type, 9 words
 * differ in func_001E0840 (of 282). */
static __inline__ long Slot1_ckFlag(unsigned int flag, int b)
{
    return ((long)flag >> b) & 1; /* (long): the 64-bit shift */
}

/* Start a state of the reel from its first step. The helper is our guess. */
static __inline__ void Slot1Reel_setState(Slot1Reel *reel, int state)
{
    reel->state = state;
    reel->step = 0;
    reel->phase = 0;
}

/* 0 when the reel's first word is set (0x1E8E4C); else copies three floats to pos and returns 1. */
int func_001E8E48(void *reel, void *pos);

/* Set mark's (0 to 2) flag word and show or hide its scroll layer. */
void Slot1_setMark(Slot1 *self, unsigned short mark, int show, int startLit);
/* The same for the four scroll layers of a mark. */
void Slot1_setMarkLayersAt464(Slot1 *self, int show, int startLit);
void Slot1_setMarkLayersAt46C(Slot1 *self, int show, int startLit);
void Slot1_setMarkLayers(Slot1 *self, int show, int startLit);
/* The same for one of the five marks of D_0042B8D0: shows only mark sel, or hides all five. */
void Slot1_selectMark(Slot1 *self, unsigned int sel, int showAll, int armFlag);
/* The marks' blink steps, once a frame. */
void Slot1_blinkMarksAt4A2(Slot1 *self);
void Slot1_blinkMarks(Slot1 *self);
void Slot1_blinkMarksAt4A6(Slot1 *self);
void Slot1_stepMarkSelector(Slot1 *self);
void func_001E3D78(void *self, int show, int startLit);
/* The sub screen camera at eye looking at at. */
void func_001E32E8(Slot1 *self, float *eye, float *at);
/* One frame of the running game. */
void func_001E0210(Slot1 *self);
/* Draw the bonus and start the three reels. */
void func_001E0840(Slot1 *self);
/* Back to the player camera; self is not read. */
void func_001E3388(void *self);
/* Slot1's task and its debug menu. */
void func_001DFDE0(Slot1 *self);
void func_001E33B0(Slot1 *self);

#endif
