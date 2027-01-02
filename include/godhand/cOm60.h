/* include/godhand/cOm60.h - cOm60, a map object that can be thrown.
 *
 * cOm60 builds on the cGameObj record (0x5AC bytes). A thrown object keeps
 * its parent in `parent` (0 once it flies free), the throw direction in
 * `throwDir`, and a flight timer. setThrow detaches it, turns it to face the
 * direction and starts the throw effect and sound once.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_COM60_H
#define GODHAND_COM60_H

#include "godhand/cGameObj.h"

#define COM60_THROW_EFFECT  0x58
#define COM60_THROW_SE      0x117
#define COM60_THROW_PITCH   0.5235988f      /* 30 degrees */

typedef struct cOm60 {
    cGameObj base;                      /* 0x000 */
    char unk5B0[0x600 - 0x5B0];
    int parent;                         /* 0x600 nonzero while held; setThrow clears it */
    int part;                           /* 0x604 the parent's child part it hangs on (0x1B15D4) */
    char unk608[8];
    cVec ofs;                           /* 0x610 its offset from that part (func_001B15C8) */
    cVec ofsRot;                        /* 0x620 and its rotation */
    float flightTime;                   /* 0x630 counted down while it flies */
    char unk634[0xC];
    cVec throwDir;                      /* 0x640 */
    float pitch;                        /* 0x650 */
    char unk654[0xC];
    int unk660;                         /* 0x660 SetEntryParams_1B1928's on */
    short unk664;                       /* 0x664 and its se */
    unsigned char hitFlag;              /* 0x666 */
    unsigned char started;              /* 0x667 1 once the throw effect has run */
    int seHandle;                       /* 0x668 */
} cOm60;

/* 0x66C of fields, padded to 8 by the longs in cGameObj. */
typedef char cOm60_size_check[(sizeof(cOm60) == 0x670) ? 1 : -1];
typedef char cOm60_end_check[((int)&((cOm60 *)0)->seHandle == 0x668) ? 1 : -1];
typedef char cOm60_part_check[((int)&((cOm60 *)0)->part == 0x604) ? 1 : -1];
typedef char cOm60_ofs_check[((int)&((cOm60 *)0)->ofs == 0x610) ? 1 : -1];
typedef char cOm60_ofsRot_check[((int)&((cOm60 *)0)->ofsRot == 0x620) ? 1 : -1];
typedef char cOm60_unk660_check[((int)&((cOm60 *)0)->unk660 == 0x660) ? 1 : -1];
typedef char cOm60_unk664_check[((int)&((cOm60 *)0)->unk664 == 0x664) ? 1 : -1];

/* cGameObj.actorId of the bomb that can be kicked (0x129DA8). */
#define COM60_ID_BOMB 0x364

/* Nonzero while something holds the object (0013c618.c). */
int cOm60_ckParent(cOm60 *self);
/* Let go of the object with velocity dir; time above 0 sets the flight timer. */
void cOm60_setThrow(cOm60 *self, cVec *dir, float time);

/* Set unk660 to on and unk664 to se, and clear hitFlag (0x1B1928).
 * cEm00_createHeld passes 1 and GetSeqSEBase's value plus 0x11 (0x26A7C4, 0x26A7D0). */
void SetEntryParams_1B1928(cOm60 *self, int on, short se);
/* Attach the object to child part of parent, at offset ofs and rotation rot (0x1B15C8). parent is
 * an int, as the field is. */
void func_001B15C8(cOm60 *self, int parent, int part, float *ofs, float *rot);

#endif
