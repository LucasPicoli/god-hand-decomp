/* include/godhand/cOmea.h - cOmea, the treasure box.
 *
 * The class name is retail's: its type-info function (func_001BF428)
 * registers "5cOmea" (D_004296D0) over cOmBase, ChkTreasureBox__5cOmea is
 * cOmea_ChkTreasureBox (0x1BEA40), and func_001BEBA0 is in its phase table
 * D_003BDE08 (0x3BDE14). The field names are ours. Only the fields those two
 * functions use are named; the record's size isn't checked here.
 */
#ifndef GODHAND_COMEA_H
#define GODHAND_COMEA_H

#include "godhand/cOmBase.h"

typedef struct cOmea {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    unsigned int unk600;                /* 0x600 bit 0 set: cOmea_ChkTreasureBox offers no button */
    int prize;                          /* 0x604 item id drawn from the prize table */
    cOmBase *item;                      /* 0x608 the prize object shown over the box */
    int timer;                          /* 0x60C */
} cOmea;

#endif
