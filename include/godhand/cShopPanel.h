/* include/godhand/cShopPanel.h - the shop panels of the subscreen (reels,
 * techniques).
 *
 * Both shops draw six rows of entries from the panel's entry table and keep
 * a scroll position and a cursor into the record list. Field names come from
 * the shop draw steps (func_00169358, func_00169DF8) and the command-icon
 * helper func_0016BCE0; unkNNN stays where nobody has named a field.
 */
#ifndef GODHAND_CSHOPPANEL_H
#define GODHAND_CSHOPPANEL_H

#include "godhand/cIDMenuPanel.h"
#include "godhand/cGameObj.h"

#define SHOP_ROWS        6
#define SHOP_INPUTS      5                     /* combo inputs shown at once */

/* Entry-table indexes; a row's entry is the base plus the row. */
#define SHOP_ROW_NAME    5
#define SHOP_ROW_PRICE   11
#define SHOP_ROW_LOCK    17
#define SHOP_SCROLLBAR   23
#define SHOP_ROW_NUMBER  24
#define SHOP_ENT_HELP    30
#define SHOP_ROW_NEW     31

#define SHOP_KIND_TECHNIQUE 0                  /* draw step func_00169358 */
#define SHOP_KIND_REEL      1                  /* draw step func_00169DF8 */
#define SHOP_KIND_2         2                  /* draw step func_0016A4D8 */

#define SHOP_ITEMS       31                    /* entries of the reel item table D_0042AD58 */

typedef struct ShopItem {
    int reel;                           /* 0x00 god reel number */
    unsigned short msg;                 /* 0x04 name message */
    char unk06[0xC - 0x6];
    int price;                          /* 0x0C */
    signed char stage;                  /* 0x10 stage that unlocks it, -1 = never */
    signed char stageMsg;               /* 0x11 */
    char unk12[2];
} ShopItem;                             /* 0x14 */

typedef char ShopItem_size_check[(sizeof(ShopItem) == 0x14) ? 1 : -1];

extern ShopItem D_0042AD58[SHOP_ITEMS];

#define SKILL_ITEMS      18                    /* entries of the third shop's table D_0042AB60 */

/* One entry of the third shop (SHOP_KIND_2), 0x1C bytes. */
typedef struct ShopSkill {
    int item;                   /* 0x00 cCoreSave stock number (0x16B7DC) */
    int prereq;                 /* 0x04 */
    int msg;                    /* 0x08 */
    int helpMsg;                /* 0x0C */
    int price;                  /* 0x10 */
    int difficulty;             /* 0x14 */
    unsigned char amount;       /* 0x18 how much buying it adds (0x16B850) */
    signed char stage;          /* 0x19 */
    char pad1A[2];
} ShopSkill;

typedef char ShopSkill_size_check[sizeof(ShopSkill) == 0x1C ? 1 : -1];

extern ShopSkill D_0042AB60[SKILL_ITEMS];

typedef struct ShopPanel {
    cIDPanelHead head;                  /* 0x00 head.step is the draw step */
    char unk64[0x88 - 0x64];
    cIDBaseEnt *tab;                    /* 0x88 placed at D_0041FE50[kind] */
    cIDBaseEnt *title;                  /* 0x8C */
    cIDBaseEnt *subtitle;               /* 0x90 */
    cIDBaseEnt *gauge;                  /* 0x94 */
    cIDBaseEnt *gaugeBack;              /* 0x98 */
    char unk9C[0xA8 - 0x9C];
    cIDBaseEnt *gold;                   /* 0xA8 shows the save's gold */
    cIDBaseEnt *unkAC;                  /* 0xAC hidden when D_003BD930->mode is 0, shown when 1 */
    cIDBaseEnt *arrowUp;                /* 0xB0 */
    cIDBaseEnt *arrowDown;              /* 0xB4 */
    cIDBaseEnt *frame;                  /* 0xB8 */
    cIDBaseEnt *stageName;              /* 0xBC */
    cIDBaseEnt *unkC0;                  /* 0xC0 */
    cIDBaseEnt *stageInfo;              /* 0xC4 */
    char unkC8[0xD0 - 0xC8];
    cIDBaseObj subBase;                 /* 0xD0 second display, drawn every frame */
    char unk118[0x120 - 0x118];
    cIDBaseEnt *ent[37];                /* 0x120 per-row entries, SHOP_ROW_* */
    signed char kind;                   /* 0x1B4 SHOP_KIND_* (0x168E64) */
    char unk1B5[3];
    int rowReel[SHOP_ROWS];             /* 0x1B8 reel shown on each row; for SHOP_KIND_2 the
                                         * D_0042AB60 index (0x16A868) */
    short scroll;                       /* 0x1D0 first record shown */
    short cursor;                       /* 0x1D2 */
    signed char gaugeLevel;             /* 0x1D4 */
    char unk1D5[3];
    cGameObj *player; /* 0x1D8 the player model the technique shop demonstrates on */
    char unk1DC[0x200 - 0x1DC];
    short combo;                        /* 0x200 technique being demonstrated */
    short itemCount;                    /* 0x202 */
    short unk204;                       /* 0x204 D_0042AB60 entries on offer */
    char unk206[0x210 - 0x206];
    cIDBaseObj inputBase; /* 0x210 the combo input display, entry 0 drawn once per shown input */
    char unk258[0x260 - 0x258];
    short inputTimer[SHOP_INPUTS];      /* 0x260 frames each shown input stays up */
    char unk26A[2];
    int input[SHOP_INPUTS];             /* 0x26C input shown in each slot, 0 = none */
    unsigned short prevMotion;          /* 0x280 player's motionFlags last frame */
    unsigned short inputNum;            /* 0x282 next input of the combo */
    char unk284[0x286 - 0x284];
    unsigned char closed;               /* 0x286 */
} ShopPanel;

typedef char ShopPanel_subBase_check[((int)&((ShopPanel *)0)->subBase == 0xD0) ? 1 : -1];
typedef char ShopPanel_inputBase_check[((int)&((ShopPanel *)0)->inputBase == 0x210) ? 1 : -1];
typedef char ShopPanel_inputTimer_check[((int)&((ShopPanel *)0)->inputTimer == 0x260) ? 1 : -1];

#endif
