/* include/godhand/cSubScrMenu.h - the sub-screen menu (retail class 11cSubScrMenu).
 *
 * The status screen of the pause menu: an id display object (cIDObj head,
 * obj.state the row under the cursor, obj.step the stage picture change)
 * with three more displays: the status panel (difficulty marks and the
 * vital, life and heat gauges), the item panel (god items and reel items)
 * and the level panel. Each display keeps the entries it looks up by id.
 * The page keys pick one of the open stages; its picture is read from disc
 * into the menu's kept file (FileHolder_reload) and cross-faded in.
 *
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact.
 */
#ifndef GODHAND_CSUBSCRMENU_H
#define GODHAND_CSUBSCRMENU_H

#include "godhand/cIDObj.h"

#define SUBSCR_MENU_ENT_NUM      0x1F   /* entries of the main display */
#define SUBSCR_MENU_STATUS_NUM   10
#define SUBSCR_MENU_ITEM_NUM     0x13
#define SUBSCR_MENU_LEVEL_NUM    6
#define SUBSCR_MENU_ROWS         5      /* rows the cursor moves through */
#define SUBSCR_MENU_PAGE_WAIT    10     /* frames a page key holds the picture change */
#define SUBSCR_MENU_PHOTO_NUM    0x18   /* records in D_0041F718, 4 per stage (sltiu 0x18 at 0x165A74) */

#define SUBSCR_MENU_NOPAGE  0x02        /* flags: the page keys are ignored (picture being read) */
#define SUBSCR_MENU_NOOK    0x01        /* flags: OK is ignored (picture changing) */

/* One record of the photo table D_0041F718: the photo file, the stage it
 * belongs to, and the stage time in minutes after which it shows even if
 * the stage isn't cleared (or once the stage clock passes an hour). For a
 * stage after the first it shows only once the stage before is cleared
 * (bnel at 0x165A0C). The loop at 0x1659F0 steps 0x24 bytes a record,
 * passes stage - 1 to cCoreSave_ckClearStage (lhu 0x20) and compares
 * minutes (lhu 0x22) with the minutes cWorldTime_getStageHMS returns
 * (0x165A2C). */
typedef struct cSubScrMenuPhoto {
    char file[0x20];                    /* 0x00 photo file, id/photo/orivia_texNNN.tm2 */
    unsigned short stage;               /* 0x20 stage number, 1 to 6 */
    unsigned short minutes;             /* 0x22 0, 15, 30 or 45 */
} cSubScrMenuPhoto;                     /* 0x24 */
typedef char cSubScrMenuPhoto_size_check[sizeof(cSubScrMenuPhoto) == 0x24 ? 1 : -1];

typedef struct cSubScrMenu {
    cIDObj obj;                                     /* 0x000 obj.state is the picked row */
    char unk74[0x80 - sizeof(cIDObj)];
    cIDBaseEnt *ent[SUBSCR_MENU_ENT_NUM];           /* 0x080 */
    char unkFC[4];
    cIDBaseObj status;                              /* 0x100 */
    char unk148[0x158 - 0x148];
    cIDBaseEnt *statusEnt[SUBSCR_MENU_STATUS_NUM];  /* 0x158 */
    cIDBaseObj items;                               /* 0x180 */
    char unk1C8[0x1D0 - 0x1C8];
    cIDBaseEnt *itemEnt[SUBSCR_MENU_ITEM_NUM];      /* 0x1D0 god items 0..5, reel items 7..12 */
    char unk21C[0x220 - 0x21C];
    float levelProgress;                            /* 0x220 from cCoreSave_getLevelProgress
                                                     * (0x1663D0) */
    char unk224[0x230 - 0x224];
    cIDBaseObj level;                               /* 0x230 */
    char unk278[0x280 - 0x278];
    cIDBaseEnt *levelEnt[SUBSCR_MENU_LEVEL_NUM];    /* 0x280 */
    /* the file FileHolder_reload keeps (the stage picture), 0 when none */
    void *data;                                     /* 0x298 */
    int jobId;                                      /* 0x29C disc job that read it */
    signed char stageSel;                           /* 0x2A0 stage picked, 0 = none, up to stageNum */
    signed char stageShown;                         /* 0x2A1 stage whose picture is up */
    unsigned char flags;                            /* 0x2A2 SUBSCR_MENU_* */
    signed char wait;                               /* 0x2A3 frames before the picture may change */
    signed char stageNum;                           /* 0x2A4 stages open */
} cSubScrMenu;

typedef char cSubScrMenu_progress_check[(int)&((cSubScrMenu *)0)->levelProgress == 0x220
                                        ? 1 : -1];
typedef char cSubScrMenu_data_check[(int)&((cSubScrMenu *)0)->data == 0x298 ? 1 : -1];
typedef char cSubScrMenu_stageNum_check[(int)&((cSubScrMenu *)0)->stageNum == 0x2A4 ? 1 : -1];

/* The photo table: 24 photos, four per stage for stages 1 to 6, at 0, 15,
 * 30 and 45 minutes. */
extern cSubScrMenuPhoto D_0041F718[SUBSCR_MENU_PHOTO_NUM];

/* "idsubscrmenu": the name of the menu's id resource. */
extern char D_0041F6A0[];

/* The cursor's y on each row. */
extern short D_003BD9D8[SUBSCR_MENU_ROWS];

/* Free the kept file, read `name` into it again and wait for the read. */
void FileHolder_reload(cSubScrMenu *self, const char *name);

/* Draw the level progress arc and the three displays (001661d8.cc). */
void func_001661D8(cSubScrMenu *self);

/* Run cIDBase_move on the status, item and level displays (001661a0.c). */
void func_001661A0(cSubScrMenu *self);

#endif
