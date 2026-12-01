/* include/godhand/cOmBreak.h - breakable map objects that throw their parts
 * as debris.
 *
 * Each class here is a cOmBase with its effect id and kind at 0x5EC/0x5F0,
 * its damage units at 0x600, a table of cOmBreakDebris records from 0x610,
 * then a bitset of broken parts (one bit per part, from the top bit down) and
 * a timer. Records with one layout are shared by the classes that have it.
 * Names are ours; offsets are exact.
 */
#ifndef GODHAND_COMBREAK_H
#define GODHAND_COMBREAK_H

#include "godhand/cOmBase.h"
#include "godhand/objField.h"

/* Two hittable parts and a body, 19 debris records (func_00175F38,
 * func_001775C0). */
typedef struct cOmBreakPart {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0xC];
    int fxId;                           /* 0x5EC */
    int fxKind;                         /* 0x5F0 */
    char unk5F4[0xC];
    struct cDamageUnit *partHit[2];     /* 0x600 */
    struct cDamageUnit *bodyHit;        /* 0x608 */
    char unk60C[0x4];
    cOmBreakDebris debris[19];          /* 0x610..0xD30 */
    unsigned int broken[1];             /* 0xD30 */
    short timer;                        /* 0xD34 */
    char unkD36[2];
    short partHp[2];                    /* 0xD38 */
    signed char lastPart;               /* 0xD3C */
    char unkD3D[3];
} cOmBreakPart;                         /* 0xD40 */

typedef char cOmBreakPart_size_check[(sizeof(cOmBreakPart) == 0xD40) ? 1 : -1];

/* One body, 10 debris records (func_001969D8, func_00198000). */
typedef struct cOmBreakOne {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0xC];
    int fxId;                           /* 0x5EC */
    int fxKind;                         /* 0x5F0 */
    char unk5F4[0x10];
    struct cDamageUnit *bodyHit;        /* 0x604 */
    char unk608[0x8];
    cOmBreakDebris debris[10];          /* 0x610..0x9D0 */
    unsigned int broken[1];             /* 0x9D0 */
    short timer;                        /* 0x9D4 */
    char unk9D6[4];
    signed char lastPart;               /* 0x9DA */
    char unk9DB[5];
} cOmBreakOne;                          /* 0x9E0 */

typedef char cOmBreakOne_size_check[(sizeof(cOmBreakOne) == 0x9E0) ? 1 : -1];

/* The gimmick with vtable D_00426F88 (allocated at 0x315890): two parts and a
 * body child, 20 debris records (func_001A2E88, func_001A3860). */
typedef struct cOmPartBreak {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0xC];
    int effectId;                       /* 0x5EC effect started when the gimmick falls apart */
    int effectKind;                     /* 0x5F0 */
    char unk5F4[0x1C];
    cOmBreakDebris debris[20];          /* 0x610 */
    unsigned int broken[1];             /* 0xD90 */
    int brokenNum;                      /* 0xD94 */
    short timer;                        /* 0xD98 */
    char unkD9A[4];
    signed char hitPart;                /* 0xD9E part the last hit landed on */
    unsigned char hitNew;               /* 0xD9F 1 while the part the hit landed on breaks */
} cOmPartBreak;                         /* 0xDA0 */

typedef char cOmPartBreak_size_check[(sizeof(cOmPartBreak) == 0xDA0) ? 1 : -1];

/* A cOmBase object with a damage unit, its own count of placed parts and a
 * debris table it holds by pointer (cOmPartsBox_placeParts, func_001BC748). */
typedef struct cOmPartsBox {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    void *damage;                       /* 0x600 damage unit, 0 when none */
    char unk604[0x624 - 0x604];
    signed char partCount;              /* 0x624 parts placed by func_001BCB38 */
    char unk625[3];
    cOmBreakDebris *debris;             /* 0x628 */
    short timer;                        /* 0x62C */
    char unk62E[0x644 - 0x62E];
    void *coll;                         /* 0x644 */
} cOmPartsBox;

/* Switch the damage unit off, swap the meshes and place each part as debris
 * (see its definition's comment). */
void cOmPartsBox_placeParts(cOmPartsBox *self);

/* cOmPartBreak's part groups: 3 and 4 are the two parts, 2 is the body
 * child, 5 falls with it. const: the table is in .rodata, and func_001A2E88
 * reads D_00427040[5] once, outside its case 2 loop. */
extern const cOmPartGroup D_00427040[6];

/* Break the section of layer `layer` and throw the parts of group groupIdx
 * (see func_001A3860's comment). */
void func_001A3860(cOmPartBreak *self, int layer, int groupIdx);

#endif /* GODHAND_COMBREAK_H */
