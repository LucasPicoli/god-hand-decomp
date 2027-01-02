/* include/godhand/cOmBase.h - the base object of the cOm* family.
 *
 * cOmBase is the base class of the cOm* map objects (cOmWeapon derives from
 * it, and its collision bodies are cOmBase records too). One record is at
 * least 0x5E0 bytes; derived classes append their own state after it. Its
 * constructor (0x1B6E90) calls cGameObj first, so the record starts with
 * cGameObj's fields (CGAMEOBJ_FIELDS, 0x000..0x5AC) and adds three flag
 * words, a knock-back direction and a turn point. A child body's owner is
 * its cParts parent (0x148).
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field nobody has named yet stays as unkNNN padding.
 */
#ifndef GODHAND_COMBASE_H
#define GODHAND_COMBASE_H

#include "godhand/cGameObj.h"

/* Bits of cOmBase.hitFlags (0x5B4), set by the hit classifier. */
#define COMBASE_HIT_STRONG    1
#define COMBASE_HIT_PLAYER    2
#define COMBASE_HIT_KNOCKBACK 4

/* Bits of flags0 (0x5B0). Names come from what the methods do with them. */
#define COMBASE_F0_ACTIVE     0x01      /* set once the object is running */
#define COMBASE_F0_GONE       0x02      /* removed: no drops, no hit checks */
#define COMBASE_F0_DROPPED    0x10      /* the item drop already happened */
#define COMBASE_F0_PLACED     0x20      /* an item put down by the room's object list (0x1C3DB8) */

/* Bits of flags2 (0x5B8). */
#define COMBASE_FLAG_HIDDEN   0x40      /* bit 6 */
#define COMBASE_FLAG_FALL     0x10      /* bit 4 */
#define COMBASE_OBJ_HELD      0x10      /* objFlags bit 4 */

typedef struct cOmBase {
    CGAMEOBJ_FIELDS                         /* 0x000..0x5AC */
    char unk5AC[0x4];
    int flags0;                             /* 0x5B0 */
    int hitFlags;                           /* 0x5B4 bits COMBASE_HIT_* */
    int flags2;                             /* 0x5B8 */
    char unk5BC[0x4];
    cVec knock;                             /* 0x5C0 */
    cVec posB;                              /* 0x5D0 */
} cOmBase;

typedef char cOmBase_size_check[(sizeof(cOmBase) == 0x5E0) ? 1 : -1];

struct cOmSetEntry;
/* Method 19 of cOmBase's table (SetActorLink_1B7118 at 0x428ABC): keep the placement entry at
 * 0x5E0, take the item to drop from it and run the initial method. */
typedef int (*cOmBaseSetEntryFn)(void *self, const struct cOmSetEntry *entry);
/* Methods 14 and 15: setPos and setRot. */
typedef void (*cOmBaseVecFn)(void *self, const cVec *v);

/* Move the object: copy newPos into posA and the live position, and set bit 4 of flags2. */
void func_001B7E50(cOmBase *self, cVec *newPos);
/* Turn the object: copy newRot into rot and set bit 4 of flags2. */
void func_001B7EA8(cOmBase *self, const cVec *newRot);
/* Show (show 1) or hide (any other value) every mesh node on the given layer. */
void cOmBase_setMeshDispFromLayer(void *model, int layer, int show);
/* Set the alpha of every mesh node on the given layer. */
void cOmBase_setMeshAlphaFromLayer(void *model, int layer, float alpha);
/* Turn the collision of the object's model (modelHandle) on or off (cOmBase.c). */
void cOmBase_setScrSollEnable(cOmBase *self, int enable);
/* 1 when the object drops an item: not gone, not marked no-drop (0x9C3), and
 * either an explicit item or one of the actor types that drop one by default. */
long cOmBase_canItemDrop(cOmBase *self);
/* Release the object through ReleaseObj (retail dieCommon__7cOmBase). The
 * Tramp_func_001B79B0_* functions call it with their self. */
void cOmBase_dieCommon(cOmBase *self);
/* Bit 3 of flags0. Retail returns it through a 64-bit load and shift (lwu, dsra at
 * 0x1B79D4). */
long cOmBase_canCarry(cOmBase *self);
/* When self is within dist of the player and the player faces it, sets action button 3. Does
 * nothing once COMBASE_F0_GONE is set. */
void func_001B7EE0(void *self, float dist);
/* Out: the launch velocity that carries an object from start to end, peaking height above, under
 * gravity (calcParabolaVector__7cOmBaseR4cVecRC4cVecT2ff; assembly). */
void cOmBase_calcParabolaVector(cOmBase *self, cVec *out, const cVec *start, const cVec *end,
                                float height, float gravity);
/* cOmBase's initial method (slot 0x44 of its vtable at 0x428A20), which the
 * derived classes' own initial methods call first. It builds the model from
 * the pack; when that fails it releases the object and returns 0. Otherwise it
 * applies the set data's texture change (byte 0x2D minus 1) when the set data
 * at 0x5E0 has one, and rotation order 0, sets flag bits
 * in the words at 0x254 and 0x4A8 and in flags2 (COMBASE_FLAG_HIDDEN), stores
 * effNo -1, effArg 2 and 1.0 at 0x3A8, when its actor id (0x2FE) is 0x359
 * adds itself to the cockpit's track set, and returns 1. */
int func_001B6FB8(cOmBase *self);
/* Callers that still type the object as char *, int or a local record cast to
 * cOmBase *; the cast emits nothing. */
/* Mode tick: count the 0x610 timer down to 0, call the current mode's handler
 * from the table at 0x429C60, then func_002A87E8 (not for actor 0x381) and
 * func_001B76D8. Does nothing when ClearField5B4IfFlagUnset_1B76B0 returns 0. */
void cOmBase_tickModeTableSkip381(cOmBase *self);
/* 1 when obj is an item: its actor id is from 0x3C0 to 0x3FF (001b8030.c). */
long func_001B8030(struct cGameObj *obj);
/* Nonzero when the object can be picked up (0014ff00.c). */
long func_001B79E0(cOmBase *self);

/* The part count. A helper is our guess: its unsigned char result is what makes retail compute the
 * compare with it apart from another one with partNum itself (0x303FB4 in func_00303A30). */
static __inline__ unsigned char getPartNum(cOmBase *b)
{
    return b->partNum;
}

/* Child number idx of an object, or 0 when idx is out of range. Writes the
 * child count to *frame, a dead store that retail keeps at the bottom of the
 * stack frame. */
static __inline__ cParts *cOmBase_childAt(cOmBase *b, int *frame, int idx)
{
    int n;

    *frame = n = b->partNum;
    if (idx >= 0 && idx < n) {
        return b->children[idx];
    }
    return 0;
}

/* cOmBase_childAt for an index that may be out of range either way. Retail
 * builds the range test as a flag and masks it with 0xFF where it tests it,
 * as cGameObj_idInRange does. The flag is long because under SN a 64-bit flag
 * keeps the store a plain move and puts the andi 0xFF at the test; an int flag
 * costs 2 instructions. */
static __inline__ cParts *cOmBase_childAtIdx(cOmBase *b, int *frame, int idx)
{
    int n;
    long in = 0;

    *frame = n = b->partNum;
    if (idx > -1) {   /* not >= 0: func_0026BEF0 is then 1792 for 1796 instructions */
        int below = idx < n;

        in = below;
    }
    if (in & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* The same with the test as a helper of its own, whose byte result is masked at the test (slt and
 * andi 0xFF at 0x2F6354 and 0x2F6358, 0x283734 and 0x283738). The split and the comma are our
 * guess: with the store as a statement, cFxPartTrail_setup is 270 for 273 instructions, and with
 * cOmBase_childAtIdx 81 words differ (of 273). */
static __inline__ unsigned char cOmBase_hasChild(cOmBase *b, int *frame, int idx)
{
    int n;

    return (*frame = n = b->partNum, idx >= 0 && idx < n);
}

static __inline__ cParts *cOmBase_childAtByTest(cOmBase *b, int *frame, int idx)
{
    return cOmBase_hasChild(b, frame, idx) ? b->children[idx] : 0;
}

/* One group of consecutive parts of the model; objects keep a table of them. */
typedef struct cOmPartGroup {
    unsigned char first;                /* 0x00 first part */
    unsigned char num;                  /* 0x01 part count */
} cOmPartGroup;

#ifdef __cplusplus
/* 1 when lo <= v < hi. Retail's SN C++ objects build this as a flag (slt,
 * then andi 0xFF where it is tested) from reference parameters, which is
 * why the bounds are const int &. */
/* long: a 64-bit flag puts the andi at the test, not at the slt; int is 18 to 32 words off. */
static __inline__ long cOmBase_inRange(const int &v, const int &lo, const int &hi)
{
    long in = 0;

    if (v >= lo) {
        int below = v < hi;

        in = below;
    }
    return in;
}

/* Child number idx of b, or 0 when idx is below lo or past the last. A helper is our guess; retail
 * stores the part count and never reads it back (0x1C2904, 0x272E5C), as the reference does. */
static __inline__ cParts *cOmBase_childAtRange(cOmBase *b, int idx, int lo)
{
    if (cOmBase_inRange(idx, lo, b->partNum) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* The same with the part count stored through frame, for a function where retail puts all those
 * stores in one stack slot: with cOmBase_childAtRange, func_00171DE8 is 15 words off (of 249),
 * func_001C3090 36 (of 299) and cOmWeapon_SetBreak 94 (of 174). The cloth functions pass a cObj,
 * which has partNum and children at the same offsets, hence their casts. */
static __inline__ cParts *cOmBase_childAtRangeFrame(cOmBase *b, int *frame, int idx, int lo)
{
    int n = b->partNum;

    *frame = n;
    if (cOmBase_inRange(idx, lo, n) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}
#endif

/* The anchor point objects are placed and turned around (func_00249770, cGameObj_placeBeforeAnchor). */
extern cVec D_005850B0;

/* The object cObj_spinAndOfferCut runs on (mode 0 of D_003BDE30); its name is ours. */
typedef struct cOmCutPoint {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x602 - 0x5E0];
    short wait;                         /* 0x602 frames left in phase 2 */
} cOmCutPoint;

typedef char cOmCutPoint_wait_check[((int)&((cOmCutPoint *)0)->wait == 0x602) ? 1 : -1];

#endif
