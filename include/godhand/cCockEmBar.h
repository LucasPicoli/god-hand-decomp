/* include/godhand/cCockEmBar.h - cCockEmBar, a cockpit bar of five cIDBase
 * displays: the main one and four more at 0xA0, 0xF0, 0x140 and 0x190
 * (0x50 bytes apart).
 *
 * The class name is retail's: func_0013D048 sits in the method table at
 * 0x41DE90, right before the "10cCockEmBar" type string (0x41DEC8), as
 * cCockBossBar_roomInit (0x13C818) sits in the table right before
 * "12cCockBossBar". The field names are ours; offsets are exact.
 */
#ifndef GODHAND_CCOCKEMBAR_H
#define GODHAND_CCOCKEMBAR_H

#include "godhand/cIDBase.h"

#define COCKEMBAR_PART_SIZE 0x50
#define COCKEMBAR_PART_NUM  4

/* A cIDBase display padded to the 0x50-byte spacing of the parts. */
typedef struct cCockEmBarPart {
    cIDBaseObj base;
    char unk48[COCKEMBAR_PART_SIZE - sizeof(cIDBaseObj)];
} cCockEmBarPart;

typedef struct cCockEmBar {
    cIDBaseObj base;                            /* 0x000 */
    char unk48[0xA0 - sizeof(cIDBaseObj)];
    cCockEmBarPart part[COCKEMBAR_PART_NUM];    /* 0x0A0 */
} cCockEmBar;                                   /* 0x1E0: func_00141678 builds it at DispMgr+0xCC0
                                                 * and the next display at +0xEA0 (0x141710,
                                                 * 0x141714) */

typedef char cCockEmBarPart_size_check[(sizeof(cCockEmBarPart) == COCKEMBAR_PART_SIZE) ? 1 : -1];
typedef char cCockEmBar_part_check[((int)&((cCockEmBar *)0)->part == 0xA0) ? 1 : -1];
typedef char cCockEmBar_size_check[(sizeof(cCockEmBar) == 0x1E0) ? 1 : -1];

/* Load the five displays from id resource 1: the main one (item 6), part[2]
 * (7), part[3] (8), part[0] (0x1B) and part[1] (0x1C), in that order.
 * Slot 0x14 of the method table at 0x41DE90. */
void func_0013D048(cCockEmBar *self);

#endif
