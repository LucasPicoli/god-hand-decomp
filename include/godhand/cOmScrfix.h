/* include/godhand/cOmScrfix.h - cOmScrfix, an object made of loose parts.
 *
 * The class name is retail's (table D_00429C80, which holds func_001C28A0 at 0x429CC4); the field
 * names are ours. */
#ifndef GODHAND_COMSCRFIX_H
#define GODHAND_COMSCRFIX_H

#include "godhand/cOmBase.h"

typedef struct cOmScrfix {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x60C - 0x5E0];
    signed char unk60C;                 /* 0x60C parts from 1 up to this one are cut loose
                                         * (0x1C28F8) */
    char unk60D[3];
    short timer610;                     /* 0x610 cOmBase_tickModeTableSkip381 counts it down
                                         * (0x1C29F0) */
} cOmScrfix;
typedef char cOmScrfix_chk_60C[(int)&((cOmScrfix *)0)->unk60C == 0x60C ? 1 : -1];
typedef char cOmScrfix_chk_610[(int)&((cOmScrfix *)0)->timer610 == 0x610 ? 1 : -1];

/* Its set-up method (001c28a0.cc). */
int func_001C28A0(cOmScrfix *self);

#endif /* GODHAND_COMSCRFIX_H */
