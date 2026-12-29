/* include/godhand/cOmGiveTake.h - an object that both hits and can be hit. */
#ifndef GODHAND_COMGIVETAKE_H
#define GODHAND_COMGIVETAKE_H

#include "godhand/cOmBase.h"

struct cDamageGive;
struct cDamageTake;

/* The object's record, 0x640 bytes (the allocation at 0x3165D4, for InitAndClearVuFieldsB).
 * func_001B8A50 is mode 0 of D_003BDD98 (0x3BDD9C), which func_001B8990 calls (0x1B8A28); the
 * class's table D_00428C20 holds func_001B8990 (0x428C74) and cOmGiveTake_init (0x428C64). Field
 * names are ours. */
typedef struct cOmGiveTake {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x20];
    cVec home;                          /* 0x600 pos at phase 0, restored on landing */
    cVec vel;                           /* 0x610 */
    struct cDamageGive *give;           /* 0x620 */
    struct cDamageTake *take;           /* 0x624 */
    short timer;                        /* 0x628 */
    char unk62A[2];
    int se;                             /* 0x62C handle from cSnd_SeCall_2CBA48 (0x1B8B80) */
    unsigned char launched;             /* 0x630 set by the first launch timer (0x1B8B10) */
    char unk631[0xF];
} cOmGiveTake;

typedef char cOmGiveTake_size_check[sizeof(cOmGiveTake) == 0x640 ? 1 : -1];
typedef char cOmGiveTake_chk_give[(int)&((cOmGiveTake *)0)->give == 0x620 ? 1 : -1];

#endif /* GODHAND_COMGIVETAKE_H */
