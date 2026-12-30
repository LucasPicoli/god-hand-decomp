/* include/godhand/cCockLoading.h - cCockLoading, the loading display.
 *
 * DispMgr keeps it at 0x3A0 (DispMgr.nowLoading). It starts with a cIDBase
 * display object (id resource 1, item 2); after it come two UV scroll channels and
 * a few fields that the setup fills from the display entries.
 *
 * func_0013EE58 runs it. In a slot, `two` and `one` are the scrolled x and y;
 * copyA and copyB are written through as z and w.
 *
 * The class name is retail's: func_0013ECF0 (0x41E104, slot 0x14) and
 * cCockLoading_setup (0x41E10C, slot 0x1C) are in the method table
 * D_0041E0F0, right before the "12cCockLoading" type string (0x41E128).
 * Retail's cNowLoading (executeTask__11cNowLoading) is another class: the
 * now-loading task, whose body sets this display up and draws it. The field
 * names are ours; offsets are exact.
 */
#ifndef GODHAND_CCOCKLOADING_H
#define GODHAND_CCOCKLOADING_H

#include "godhand/cIDBase.h"

#define COCKLOADING_SLOT_NUM    2       /* entries 0 and 1 each get a slot */
#define COCKLOADING_SLOT_ONE    1.0f
#define COCKLOADING_SLOT_TWO    2.0f
#define COCKLOADING_BAR_LEN     256.0f  /* value of barLen at setup */

/* One slot: a UV scroll channel, constants plus two values copied from a display entry. */
typedef struct cCockLoadingSlot {
    float two;                          /* 0x00 starts at 2.0; scrolls, wraps from 3.0 to 1.0 */
    float one;                          /* 0x04 starts at 1.0; scrolls, wraps from 2.0 to 0 */
    float copyA;                        /* 0x08 copy of the entry's f70[1] */
    float copyB;                        /* 0x0C copy of the entry's f70[3] */
} cCockLoadingSlot;                     /* 0x10 */

typedef struct cCockLoading {
    cIDBaseObj base;                    /* 0x00 */
    char unk48[0x90 - sizeof(cIDBaseObj)];
    cCockLoadingSlot slot[COCKLOADING_SLOT_NUM]; /* 0x90 */
    float slide;                        /* 0xB0 0..256, added to entry 2's x; cleared at setup */
    float barX;                         /* 0xB4 posX of display entry 2 */
    float barLen;                       /* 0xB8 256 at setup; func_0013EE58 ramps it 0..256 */
    unsigned char unkBC;                /* 0xBC cleared at setup */
    char unkBD;
    short msg;                          /* 0xBE message entry 3 shows, -1 hides it */
} cCockLoading;                         /* 0xC0 */

typedef char cCockLoading_chk_slot[((int)&((cCockLoading *)0)->slot == 0x90) ? 1 : -1];
typedef char cCockLoading_chk_barX[((int)&((cCockLoading *)0)->barX == 0xB4) ? 1 : -1];
typedef char cCockLoading_chk_msg[((int)&((cCockLoading *)0)->msg == 0xBE) ? 1 : -1];
typedef char cCockLoading_size_check[sizeof(cCockLoading) == 0xC0 ? 1 : -1];

/* Load the display (id resource 1, item 2), then set msg to -1. Returns
 * cIDBase_initialize's result. DispMgr_reset calls it at 0x140D70. */
int func_0013ECF0(cCockLoading *self);

/* Set the display up: initialise its four entries, restart the animation,
 * mark it playing, give both slots their constants and the values copied
 * from entries 0 and 1, and take the bar position from entry 2. */
void cCockLoading_setup(cCockLoading *self);

#endif
