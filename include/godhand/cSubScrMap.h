/* include/godhand/cSubScrMap.h - cSubScrMap, the stage map of the sub screen.
 *
 * Retail's name: its type-info function func_00164E88 registers "10cSubScrMap".
 * func_001627D8 sets it up (ID set 7) and hands it to func_00162C98 and
 * func_001645E0; func_001643F8 moves its cursor. Field names are ours.
 */
#ifndef GODHAND_CSUBSCRMAP_H
#define GODHAND_CSUBSCRMAP_H

#include "godhand/cIDObj.h"

#define SUBSCR_MAP_ENT_NUM  0x1C

typedef struct cSubScrMap {
    cIDObj obj;                         /* 0x000 */
    char unk74[0x80 - sizeof(cIDObj)];
    cIDBaseEnt *ent[SUBSCR_MAP_ENT_NUM]; /* 0x080 entry 0 is the marker on the road */
    signed char stage;                  /* 0x0F0 number of stages cleared in a row */
    char unkF1[0x120 - 0xF1];
    float curveFrom;                    /* 0x120 the marker's place on the curve at D_00567D70 */
    float curveTo;                      /* 0x124 where func_00163840 moves it */
    char unk128[0x130 - 0x128];
    short cursor;                       /* 0x130 0..3 */
    char unk132[2];
    unsigned short result;              /* 0x134 the stage number func_001645E0 picks; 0 restarts the
                                         * stage at choice's start point */
    short choice;                       /* 0x136 */
} cSubScrMap;

typedef char cSubScrMap_stage_check[((int)&((cSubScrMap *)0)->stage == 0xF0) ? 1 : -1];
typedef char cSubScrMap_choice_check[((int)&((cSubScrMap *)0)->choice == 0x136) ? 1 : -1];

#endif
