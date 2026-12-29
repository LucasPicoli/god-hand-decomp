/* include/godhand/cOmEntry.h - an object with an entry in the save record's item table
 * (D_00569B70): func_001C0450 registers it again when it changes, and cCoreSave_spawnItems
 * rebuilds it. Field names are ours. */
#ifndef GODHAND_COMENTRY_H
#define GODHAND_COMENTRY_H

#include "godhand/cOmBase.h"

typedef struct cOmEntry {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x662 - 0x5E0];
    unsigned short entryId;             /* 0x662 id the entry is registered under */
    char unk664[0x676 - 0x664];
    unsigned char state;                /* 0x676 state bits; with bit 1 the rotation is watched */
    unsigned char statePrev;            /* 0x677 state at the last registration */
    char unk678[0x67C - 0x678];
    int dropItemPrev;                   /* 0x67C dropItem at the last registration */
} cOmEntry;

#endif /* GODHAND_COMENTRY_H */
