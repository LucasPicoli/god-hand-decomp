/* include/godhand/cIDTimedSet.h - eight cIDBase displays, each stepped while its timer runs
 * (func_0013E0B0). The type and field names are guesses. */
#ifndef GODHAND_CIDTIMEDSET_H
#define GODHAND_CIDTIMEDSET_H

#include "godhand/cIDBase.h"

#define IDTIMEDSET_NUM       8
#define IDTIMEDSET_WORK_NUM  11

/* One display in its 0x50-byte slot. */
typedef struct cIDBaseSlot {
    cIDBaseObj id;
    char unk48[8];
} cIDBaseSlot;

typedef struct cIDTimedSet {
    char unk000[0x90];
    cIDBaseSlot sub[IDTIMEDSET_NUM];            /* 0x090 */
    cIDBaseEnt *work[IDTIMEDSET_WORK_NUM];      /* 0x310 entries 0 to 10 of the display in turn */
    signed char timer[IDTIMEDSET_NUM];          /* 0x33C frame count, -1 when idle */
} cIDTimedSet;

#endif
