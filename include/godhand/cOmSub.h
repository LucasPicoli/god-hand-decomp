/* include/godhand/cOmSub.h - cOmSub, the move record a map object follows.
 *
 * An object owns one record. initMove1_pos and initMove1_ang bind it to an
 * object (obj) and one of that object's entries (ent) and copy two vectors
 * in. setReverse picks the direction the path is walked and swaps which of
 * the two end values (0x138, 0x13C) is the current pair (0x130, 0x134), then
 * recomputes the model parts: obj first, then the up to eight parts held at
 * 0xC.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_COMSUB_H
#define GODHAND_COMSUB_H

#include "godhand/cVecType.h"

#define COMSUB_PART_COUNT   8
#define COMSUB_REVERSED     1           /* setReverse argument and state */

typedef struct cOmSub {
    unsigned char mode;                 /* 0x00 cleared by setReverse */
    unsigned char reverse;              /* 0x01 1 while the path runs backwards */
    unsigned char type;                 /* 0x02 index into the move table */
    char unk03;
    void *obj;                          /* 0x04 the object the record is bound to */
    void *ent;                          /* 0x08 the entry of obj it follows */
    void *part[COMSUB_PART_COUNT];      /* 0x0C model parts to recompute, 0 ends a slot */
    char unk2C[0x70 - 0x2C];
    cVec basePos;                       /* 0x70 the entry's position (initMove1_pos, 0x1C6910) */
    cVec baseRot;                       /* 0x80 the entry's rotation (initMove1_pos, 0x1C6938) */
    cVec movePos;                       /* 0x90 travel added to basePos (0x1C7164) */
    cVec moveRot;                       /* 0xA0 travel added to baseRot (0x1C71AC) */
    cVec endPos;                        /* 0xB0 the walk's end (cOmSub_setEndPos, 0x1C77D8) */
    cVec endRot;                        /* 0xC0 (0x1C7210, 0x1C72F4) */
    cVec startPos;                      /* 0xD0 the walk's start (0x1C7184, 0x1C723C) */
    cVec startRot;                      /* 0xE0 (0x1C71CC, 0x1C7264) */
    char unkF0[0x130 - 0xF0];
    float curA;                         /* 0x130 current pair */
    float curB;                         /* 0x134 */
    float endA;                         /* 0x138 end pair */
    float endB;                         /* 0x13C */
} cOmSub;

/* Set the walk's start and end from the base and the travel, in the direction reverse
 * picks (001c7138.c). */
void func_001C7138(cOmSub *self);

typedef char cOmSub_size_check[sizeof(cOmSub) == 0x140 ? 1 : -1];
typedef char cOmSub_basePos_check[(int)&((cOmSub *)0)->basePos == 0x70 ? 1 : -1];
typedef char cOmSub_startRot_check[(int)&((cOmSub *)0)->startRot == 0xE0 ? 1 : -1];
typedef char cOmSub_curA_check[(int)&((cOmSub *)0)->curA == 0x130 ? 1 : -1];

#endif
