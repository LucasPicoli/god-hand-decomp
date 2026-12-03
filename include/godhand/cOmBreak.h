/* include/godhand/cOmBreak.h - breakable map objects that throw their parts
 * as debris.
 *
 * Each class here is a cOmBase with its effect id and kind at 0x5EC/0x5F0,
 * its damage units at 0x600, a table of cOmBreakDebris records from 0x610,
 * then a bitset of broken parts (one bit per part, from the top bit down) and
 * a timer. Records with one layout are shared by the classes that have it.
 * The class names in the comments are retail's type names, which follow each
 * class's vtable; the record names are ours. Offsets are exact.
 */
#ifndef GODHAND_COMBREAK_H
#define GODHAND_COMBREAK_H

#include "godhand/cOmBase.h"
#include "godhand/objField.h"

/* Two hittable parts and a body, 19 debris records. Two classes have this
 * layout, cOl12 and cOl13 (retail's type names): func_001756D8 and
 * func_00176D60 set them up, and func_00175F38 and func_001775C0 are their
 * mode handlers. */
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

/* Their part groups: D_00421290 for cOl12, D_004213A0 for cOl13. const: a .rodata table; SN keeps its byte pairs out of
 * reload paths (non-const: 57 words off in func_00175F38 and func_001775C0). */
extern const cOmPartGroup D_00421290[];
extern const cOmPartGroup D_004213A0[];

/* One hittable part and a body, 10 debris records. Two classes have this
 * layout, cOm22 and cOm23: func_00196188 and func_001977B0 set them up, and
 * func_001969D8 and func_00198000 are their mode handlers. */
typedef struct cOmBreakOne {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0xC];
    int fxId;                           /* 0x5EC */
    int fxKind;                         /* 0x5F0 */
    char unk5F4[0xC];
    struct cDamageUnit *partHit;        /* 0x600 */
    struct cDamageUnit *bodyHit;        /* 0x604 */
    char unk608[0x8];
    cOmBreakDebris debris[10];          /* 0x610..0x9D0 */
    unsigned int broken[1];             /* 0x9D0 */
    short timer;                        /* 0x9D4 */
    char unk9D6[2];
    short partHp;                       /* 0x9D8 */
    signed char lastPart;               /* 0x9DA */
    char unk9DB[5];
} cOmBreakOne;                          /* 0x9E0 */

typedef char cOmBreakOne_size_check[(sizeof(cOmBreakOne) == 0x9E0) ? 1 : -1];

/* Their part groups: D_00424ED0 for cOm22, D_00424FE0 for cOm23. const: a .rodata table; SN keeps its byte pairs out of
 * reload paths (non-const: 63 words off in func_001969D8 and func_00198000). */
extern const cOmPartGroup D_00424ED0[];
extern const cOmPartGroup D_00424FE0[];

/* cOm07: two hittable parts and a body, 18 debris records. func_001890B0
 * sets it up, func_00189818 is its mode handler. */
typedef struct cOmBreakTwo {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0xC];
    int fxId;                           /* 0x5EC */
    int fxKind;                         /* 0x5F0 */
    char unk5F4[0xC];
    struct cDamageUnit *partHit[2];     /* 0x600 */
    struct cDamageGive *bodyHit;        /* 0x608 */
    char unk60C[0x4];
    cOmBreakDebris debris[18];          /* 0x610..0xCD0 */
    short timer;                        /* 0xCD0 */
    short partHp[2];                    /* 0xCD2 */
    signed char lastPart;               /* 0xCD6 */
    char unkCD7[9];
} cOmBreakTwo;                          /* 0xCE0 */

typedef char cOmBreakTwo_size_check[(sizeof(cOmBreakTwo) == 0xCE0) ? 1 : -1];

/* Its part groups. const: a .rodata table; SN keeps its byte pairs out of
 * reload paths (non-const: 64 words off in func_00189818). */
extern const cOmPartGroup D_004236C0[];

/* cOm11: four hittable parts and a body, 25 debris records. func_001902F8
 * sets it up, func_00190D28 is its mode handler. */
typedef struct cOmBreakFour {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0xC];
    int fxId;                           /* 0x5EC */
    int fxKind;                         /* 0x5F0 */
    char unk5F4[0xC];
    struct cDamageUnit *partHit[4];     /* 0x600 */
    struct cDamageUnit *bodyHit;        /* 0x610 */
    char unk614[0xC];
    cOmBreakDebris debris[25];          /* 0x620..0xF80 */
    unsigned int broken[1];             /* 0xF80 */
    short timer;                        /* 0xF84 */
    char unkF86[2];
    short partHp[4];                    /* 0xF88 */
    signed char lastPart;               /* 0xF90 */
    char unkF91[0xF];
} cOmBreakFour;                         /* 0xFA0 */

typedef char cOmBreakFour_size_check[(sizeof(cOmBreakFour) == 0xFA0) ? 1 : -1];

/* Its part groups. const: a .rodata table; SN keeps its byte pairs out of
 * reload paths (non-const: 63 words off in func_00190D28). */
extern const cOmPartGroup D_00424010[];

/* cOm46: two hittable parts and a body, 20 debris records. func_001A0E98
 * sets it up, func_001A17C8 is its mode handler. */
typedef struct cOmBreakPart20 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0xC];
    int fxId;                           /* 0x5EC */
    int fxKind;                         /* 0x5F0 */
    char unk5F4[0xC];
    struct cDamageUnit *partHit[2];     /* 0x600 */
    struct cDamageUnit *bodyHit;        /* 0x608 */
    char unk60C[0x4];
    cOmBreakDebris debris[20];          /* 0x610..0xD90 */
    unsigned int broken[1];             /* 0xD90 */
    short timer;                        /* 0xD94 */
    char unkD96[2];
    short partHp[2];                    /* 0xD98 */
    signed char lastPart;               /* 0xD9C */
    char unkD9D[3];
} cOmBreakPart20;                       /* 0xDA0 */

typedef char cOmBreakPart20_size_check[(sizeof(cOmBreakPart20) == 0xDA0) ? 1 : -1];

/* Its part groups. const: a .rodata table; SN keeps its byte pairs out of
 * reload paths (non-const: 63 words off in func_001A17C8). */
extern const cOmPartGroup D_00426F30[];

/* cOm2d's part groups (func_0019AF80). const: a .rodata table, as its
 * siblings' are. */
extern const cOmPartGroup D_004258D8[];

/* cOm47, the gimmick with vtable D_00426F88 (allocated at 0x315890): two
 * parts and a body child, 20 debris records (func_001A26C0 sets it up;
 * func_001A2E88, func_001A3860). */
typedef struct cOmPartBreak {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0xC];
    int effectId;                       /* 0x5EC effect started when the gimmick falls apart */
    int effectKind;                     /* 0x5F0 */
    char unk5F4[0xC];
    struct cDamageUnit *partHit[2];     /* 0x600 */
    char unk608[0x8];
    cOmBreakDebris debris[20];          /* 0x610 */
    unsigned int broken[1];             /* 0xD90 */
    int brokenNum;                      /* 0xD94 */
    short timer;                        /* 0xD98 */
    short partHp[2];                    /* 0xD9A */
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
