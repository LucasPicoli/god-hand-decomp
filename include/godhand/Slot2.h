/* include/godhand/Slot2.h - the second slot machine.
 *
 * Slot2 is the casino slot machine game object, sibling of Slot1. It is a
 * state machine: `state` picks the screen, `step` walks one screen through its
 * stages, `timer` counts frames down between stages. Three reels sit at
 * +0x58, +0x140 and +0x228, 0xE8 bytes each. A layer object sits at +0x400
 * and a custom-ID work at +0x450.
 *
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_SLOT2_H
#define GODHAND_SLOT2_H

#define SLOT2_REEL_NUM     3
#define SLOT2_REEL_SIZE    0xE8
#define SLOT2_STRIP_NUM    21        /* symbols round a reel (0x1E8970) */
#define SLOT2_BET_MAX      3         /* bet level 0..3 */
#define SLOT2_END_OVER     0         /* endFlag bit: the game is over (0x1E4BBC, 0x1E4BDC) */

struct cModel;

/* Bits of Slot2Reel.doneFlag, set by func_001E8830. */
#define SLOT2_REEL_READY        0x1         /* 0x1E8898 */
#define SLOT2_REEL_SPUN         0x2         /* 0x1E8904 */
#define SLOT2_REEL_STOPPED      0x4         /* 0x1E8D78 */

/* Every part of the machine runs the same small state machine: a screen,
 * a step inside it and a phase inside the step. */
typedef struct Slot2Reel {
    struct cModel *model;           /* 0x00 the drum (0x1E8844, 0x1E8D58), TurnObj's
                                     * target; only its cModel part is used here */
    int state;                      /* 0x04 */
    int step;                       /* 0x08 */
    int phase;                      /* 0x0C */
    int timer;                      /* 0x10 frames the reel still gains speed (0x1E88D0) */
    char unk14[0x40];
    int strip[SLOT2_STRIP_NUM];     /* 0x54 the symbols round the drum (0x1E89D4) */
    int sym[3];                     /* 0xA8 symbol on the top, middle, bottom row */
    unsigned short num;             /* 0xB4 symbols in strip (Ring_pickByAngle 0x1E8ECC) */
    char unkB6[2];
    float angle;                    /* 0xB8 turn per frame in radians (0x1E8D04) */
    float angleMax;                 /* 0xBC the most angle grows to (0x1E891C) */
    unsigned int doneFlag;          /* 0xC0 SLOT2_REEL_* */
    int target;                     /* 0xC4 symbol to stop on, 9 for none (0x1E5638 sw,
                                     * 0x1E8974, 0x1E89D8) */
    unsigned char stopMode;         /* 0xC8 (0x1E5644 sb) */
    char unkC9[3];
    int exclude[3];                 /* 0xCC the last reel's copy of the middle reel's result
                                     * (0x1E5800 to 0x1E5808) */
    int result[3];                  /* 0xD8 (0x1E578C, 0x1E57F8, 0x1E57FC) */
    float stopDeg;                  /* 0xE4 the angle to stop at, in degrees (0x1E8C78) */
} Slot2Reel;                        /* 0xE8 */

typedef struct Slot2Panel {         /* the prize board at +0x310; Slot1 has one at +0x370 */
    int unk00;
    int state;                      /* 0x04 */
    int step;                       /* 0x08 */
    int phase;                      /* 0x0C */
    char unk10[0x44];
    unsigned int doneFlag;          /* 0x54 bit 0 = the board is settled */
} Slot2Panel;                       /* 0x58 */

typedef struct Slot2 {
    char unk00[4];
    int state;                      /* 0x004 screen */
    int step;                       /* 0x008 stage inside the screen */
    int phase;                      /* 0x00C stage inside the step */
    int timer;                      /* 0x010 frames until the next stage */
    char unk14[0x14];
    int coinUnit;                   /* 0x028 gold per paid coin */
    int coinNum;                    /* 0x02C coins still to pay */
    char unk30[0x24];
    int endFlag;                    /* 0x054 SLOT2_END_OVER bit; read unsigned (0x1E4BBC lwu) */
    Slot2Reel reel[SLOT2_REEL_NUM]; /* 0x058 */
    Slot2Panel panel;               /* 0x310 */
    int betCost;                    /* 0x368 gold per bet level */
    int unk36C[6];                  /* 0x36C prize per line */
    int drawOdds[4];                /* 0x384 one in this many, per prize line (0x1E5490) */
    char unk394[0xC];
    int layerId[10];                /* 0x3A0 scroll layer ids; D_0042BAF0 lists the marks.
                                     * Slot2_hideLayerIds runs on over lineLayer and 0x3CC */
    int lineLayer;                  /* 0x3C8 layer shown for the line marks */
    char unk3CC[4];
    unsigned short slotId;          /* 0x3D0 */
    unsigned short betLv;           /* 0x3D2 */
    int jackpotLine;                /* 0x3D4 prize line 2..5 */
    unsigned char pattern;          /* 0x3D8 reel pattern, 0..4; also the lit layer mark */
    char unk3D9[3];
    int camera;                     /* 0x3DC camera record in use */
    unsigned short markFlag[5];     /* 0x3E0 bit 15 = start lit, bit 14 = on */
    char unk3EA[2];
    int seId[3];                    /* 0x3EC sound handle per reel */
    char unk3F8[8];
    char layer[0x50];               /* 0x400 */
    char customId[0x5A];            /* 0x450 */
    unsigned short scroll;          /* 0x4AA */
    char unk4AC[0x5D4];
    unsigned short menuSel;         /* 0xA80 menu cursor 0..7 */
} Slot2;                            /* at least 0xA82 */

/* Fails to compile if a field drifts from the offset retail uses. */
typedef char Slot2_layerId_check[(int)&((Slot2 *)0)->layerId == 0x3A0 ? 1 : -1];
typedef char Slot2_endFlag_check[(int)&((Slot2 *)0)->endFlag == 0x54 ? 1 : -1];
typedef char Slot2_layer_check[(int)&((Slot2 *)0)->layer == 0x400 ? 1 : -1];
typedef char Slot2_seId_check[(int)&((Slot2 *)0)->seId == 0x3EC ? 1 : -1];
typedef char Slot2_menuSel_check[(int)&((Slot2 *)0)->menuSel == 0xA80 ? 1 : -1];

typedef struct Slot2DrawOdds {
    int odds[4];
} Slot2DrawOdds;

/* The prize lines: one each for the first three odds, then four to draw from (0x1E5558,
 * 0x1E5578). */
typedef struct Slot2LineTbl {
    int line[7];
} Slot2LineTbl;

extern const Slot2LineTbl D_0042B938;

/* One frame of a reel: spin, pick the stop, settle on it. */
void func_001E8830(Slot2Reel *self);
/* Store the symbol at the drum's angle and its two neighbours in sym. Slot1's reels use it too. */
void Ring_pickByAngle(Slot2Reel *self);

/* Draw the prize line and the reel pattern, then stop the reels a second apart (0x1E5448). */
void Slot2_StopReels(Slot2 *self);

/* Clear a prize board's first 0x54 bytes and store a1 in its first word. */
void InitClearStructAndSet_1E79A8(int *a0, int a1);

/* The slot machine task (0x1E4970): fade in, run the game, fade back. */
void Slot2_Execute(Slot2 *self);
/* Per-frame update: Slot2_Execute calls it (0x1E4BC0) until SLOT2_END_OVER is set. */
void Slot2_update(Slot2 *self);
/* Line marks: on shows the layer, lit sets the start-lit bit. */
void Slot2_setLineMark(Slot2 *self, int on, int lit);
void func_001E6C80(Slot2 *self, int on, int lit);
void func_001E6D48(Slot2 *self, int on, int lit);
void func_001E6E10(Slot2 *self, int on, int lit);
/* Show the payline mark layers; all 0 leaves only the middle one. */
void Slot2_showMarkLayers(Slot2 *self, int all);
/* Switch to the sub-screen camera and copy eye and at into it. */
void func_001E6870(Slot2 *self, float *eye, float *at);
/* Switch back to the player camera. self is not read; Slot2_Execute passes it (0x1E4CB4). */
void func_001E6910(Slot2 *self);

#endif
