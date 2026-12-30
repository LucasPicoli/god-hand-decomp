/* include/godhand/DispMgr.h - DispMgr, the registry of display sub-records.
 *
 * The game's one DispMgr is at 0x464080; every reader reaches it through the
 * pointer Cockpit. A DispMgr holds eleven sub-records at fixed offsets, then a table of
 * registered objects at 0x22F0 (12 bytes per slot). func_00140BF0 registers
 * a sub-record in the first free slot and DispMgr_reset (src/cod/00140c88.c)
 * walks the table to call every object's reset method.
 *
 * Field names are ours, taken from the functions that read and write them.
 * Offsets are exact. A field we can't name yet stays as unkNN padding.
 */
#ifndef GODHAND_DISPMGR_H
#define GODHAND_DISPMGR_H

#include "godhand/cIDBase.h"
#include "godhand/cIDBaseScreen.h"
#include "godhand/cCockActButton.h"
#include "godhand/cCockAlert.h"
#include "godhand/cCockBossBar.h"
#include "godhand/cCockEmBar.h"
#include "godhand/cCockGameOver.h"
#include "godhand/cCockLastBossBar.h"
#include "godhand/cCockMess.h"
#include "godhand/cCockLoading.h"
#include "godhand/cCockGetPoint.h"
#include "godhand/cCockItem.h"
#include "godhand/cCockPrintData.h"
#include "godhand/cCockTutorial.h"
#include "godhand/cCockScroll.h"
#include "godhand/TrackSet.h"

#define DISPMGR_SLOT_NUM  0x11          /* FindFreeSlotIndex_140C58 stops at 0x11 */
#define DISPMGR_SLOT_OFS  0x22F0        /* byte offset of slot[0] */

/* A g++ 2.x vtable entry of a registered sub-record. */
typedef struct DispMgrSubMethod {
    short delta;                        /* added to the object before the call */
    short index;
    void (*pfn)(void *self);
} DispMgrSubMethod;

#define DISPMGR_SUB_HOOK   3            /* vtable entry cCockPlBar_initData calls */
#define DISPMGR_SUB_MOVE   4            /* vtable entry func_00140E58 calls */
#define DISPMGR_SUB_TRANS  5            /* vtable entry func_001410A8 calls */

/* The head every registered sub-record shares: its vtable at 0x80. */
typedef struct DispMgrSub {
    char unk00[0x77];
    unsigned char noMove;               /* 0x77 non-zero: func_00140E58 skips it (0x140EF8) */
    unsigned char noTrans;              /* 0x78 non-zero: func_001410A8 skips it (0x141570) */
    char unk79[0x80 - 0x79];
    DispMgrSubMethod *vt;               /* 0x80 */
} DispMgrSub;

typedef struct DispMgrSlot {
    int kind;                           /* 0x0 what the sub-record is, 0 = free is judged on obj */
    void *obj;                          /* 0x4 the registered sub-record, 0 when the slot is free */
    int unk8;
} DispMgrSlot;                          /* 0xC */

/* The player bar (cCockPlBar, registered as kind 3). */
typedef struct cCockPlBar {
    DispMgrSub head;                    /* 0x000 */
    char unk084[0x90 - sizeof(DispMgrSub)];
    unsigned int flags;                 /* 0x090 bit 24 set by cHeatSys_AddHeatGage at 120 heat */
    char unk094[0xE0 - 0x94];
    cIDBaseObj unkE0;                   /* 0x0E0 built by func_00141678, as the two below */
    char unk128[0x190 - 0xE0 - sizeof(cIDBaseObj)];
    cIDBaseObj unk190;                  /* 0x190 */
    char unk1D8[0x210 - 0x190 - sizeof(cIDBaseObj)];
    cIDBaseObj unk210;                  /* 0x210 */
    char unk258[0x280 - 0x210 - sizeof(cIDBaseObj)];
} cCockPlBar;                           /* 0x280 */

/* The radar, retail's cCockRader: its table D_0041E6C8 is stored at DispMgr+0x760 (0x1417D4),
 * the vtable word of the record at 0x6E0. */
typedef struct cCockRader {
    cIDBaseObj base;                    /* 0x000 */
    char unk048[0x4B0 - sizeof(cIDBaseObj)];
    cIDBaseObj unk4B0;                  /* 0x4B0 built by func_00141678, as the two below */
    char unk4F8[0x500 - 0x4B0 - sizeof(cIDBaseObj)];
    cIDBaseObj unk500;                  /* 0x500 */
    char unk548[0x550 - 0x500 - sizeof(cIDBaseObj)];
    cIDBaseObj unk550;                  /* 0x550 */
    char unk598[0x5E0 - 0x550 - sizeof(cIDBaseObj)];
} cCockRader;                           /* 0x5E0 */

typedef struct DispMgr {
    cCockGameOver gameOver;             /* 0x0000 the game-over panel */
    cCockLoading nowLoading;            /* 0x03A0 the loading display (cCockLoading_setup) */
    cCockPlBar plBar;                   /* 0x0460 registered as kind 3 */
    cCockRader rader;                   /* 0x06E0 */
    cCockEmBar emBar;                   /* 0x0CC0 */
    cIDBaseScreen screen;               /* 0x0EA0 registered as kind 6; the action-button prompts */
    char unk1374[0x1380 - 0xEA0 - sizeof(cIDBaseScreen)];
    cCockActButton actButton;           /* 0x1380 registered as kind 7 */
    char unk1468[0x1470 - 0x1380 - sizeof(cCockActButton)];
    cCockAlert alert;                   /* 0x1470 */
    char unk1518[0x1520 - 0x1470 - sizeof(cCockAlert)];
    cCockMess mess;                     /* 0x1520 */
    cCockGetPoint getPoint;             /* 0x15C0 registered as kind 9 */
    char unk1904[0x1910 - 0x15C0 - sizeof(cCockGetPoint)];
    cCockItem item;                     /* 0x1910 registered as kind 16 */
    char unk1A18[0x1A20 - 0x1910 - sizeof(cCockItem)];
    cCockTutorial tutorial;             /* 0x1A20 */
    char unk1ADC[0x1AE0 - 0x1A20 - sizeof(cCockTutorial)];
    cCockPrintData gold;                /* 0x1AE0 the gold display, registered as kind 17 */
    cCockScroll scroll;                 /* 0x1CB0 the message banner */
    cCockBossBar bossBar;               /* 0x1DC0 */
    TrackSet track;                     /* 0x1E90 */
    cCockLastBossBar lastBossBar;       /* 0x2220 */
    DispMgrSlot slot[DISPMGR_SLOT_NUM]; /* 0x22F0 */
    unsigned char overState;            /* 0x23BC step of func_001410A8's game-over sequence;
                                         * cleared by DispMgr_reset */
    short overWait;                     /* 0x23BE frames left in the step */
} DispMgr;                              /* 0x23C0 */

typedef char cCockPlBar_size_check[(sizeof(cCockPlBar) == 0x280) ? 1 : -1];
typedef char DispMgr_nowLoading_check[((int)&((DispMgr *)0)->nowLoading == 0x3A0) ? 1 : -1];
typedef char DispMgr_plBar_check[((int)&((DispMgr *)0)->plBar == 0x460) ? 1 : -1];
typedef char cCockRader_size_check[(sizeof(cCockRader) == 0x5E0) ? 1 : -1];
typedef char DispMgr_rader_check[((int)&((DispMgr *)0)->rader == 0x6E0) ? 1 : -1];
typedef char DispMgr_emBar_check[((int)&((DispMgr *)0)->emBar == 0xCC0) ? 1 : -1];
typedef char DispMgr_alert_check[((int)&((DispMgr *)0)->alert == 0x1470) ? 1 : -1];
typedef char DispMgr_mess_check[((int)&((DispMgr *)0)->mess == 0x1520) ? 1 : -1];
typedef char DispMgr_bossBar_check[((int)&((DispMgr *)0)->bossBar == 0x1DC0) ? 1 : -1];
typedef char DispMgr_lastBossBar_check[((int)&((DispMgr *)0)->lastBossBar == 0x2220) ? 1 : -1];
typedef char DispMgr_screen_check[((int)&((DispMgr *)0)->screen == 0xEA0) ? 1 : -1];
typedef char DispMgr_actButton_check[((int)&((DispMgr *)0)->actButton == 0x1380) ? 1 : -1];
typedef char DispMgr_getPoint_check[((int)&((DispMgr *)0)->getPoint == 0x15C0) ? 1 : -1];
typedef char DispMgr_item_check[((int)&((DispMgr *)0)->item == 0x1910) ? 1 : -1];
typedef char DispMgr_tutorial_check[((int)&((DispMgr *)0)->tutorial == 0x1A20) ? 1 : -1];
typedef char DispMgr_gold_check[((int)&((DispMgr *)0)->gold == 0x1AE0) ? 1 : -1];
typedef char DispMgr_scroll_check[((int)&((DispMgr *)0)->scroll == 0x1CB0) ? 1 : -1];
typedef char DispMgr_track_check[((int)&((DispMgr *)0)->track == 0x1E90) ? 1 : -1];
typedef char DispMgr_slot_check[((int)&((DispMgr *)0)->slot == DISPMGR_SLOT_OFS) ? 1 : -1];
typedef char DispMgr_overState_check[((int)&((DispMgr *)0)->overState == 0x23BC) ? 1 : -1];
typedef char DispMgr_size_check[(sizeof(DispMgr) == 0x23C0) ? 1 : -1];

/* Clear the slots, register and set up the sub-records, then reset every registered object. */
void DispMgr_reset(DispMgr *self);
/* The per-frame update (00140e58.c). */
void func_00140E58(DispMgr *self);
/* The draw (001410a8.c). */
void func_001410A8(DispMgr *self);
/* The constructor; returns self (00141678.c). */
DispMgr *func_00141678(DispMgr *self);
/* Empty (000000.c); func_00140E58 passes itself (0x140EB4). */
void NoOp_1415E0(DispMgr *self);
/* Run the player bar's hook method (vtable entry DISPMGR_SUB_HOOK). */
void cCockPlBar_initData(cCockPlBar *self);
/* Show the current gold in the gold display, then reset the gold being added. */
void func_00143A90(cCockPrintData *self);

/* Retail's name for this word, from the script table at 0x4137A0: a pointer to the DispMgr at 0x464080, which every reader reaches through this word. */
extern DispMgr *Cockpit;

/* Empty (000000.c); func_002A67D0 passes Cockpit (0x2A698C). */
void NoOp_141620(DispMgr *self);
/* Reset the cockpit's work records. work is the DispMgr, as bytes. */
void cPlayer_resetWorkRecords(char *work);

/* Call every hook object of the list in o (0013bcc0.c). */
void cHookList_callAll(char *self);

#endif
