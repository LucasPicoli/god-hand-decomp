/* include/godhand/cOm71.h - cOm71, the racing dog (CreateObj kind 0x371).
 * A cGameObj with its own flag word at 0x600; nothing else past the base is
 * named, and the size of the object is not known.
 */
#ifndef GODHAND_COM71_H
#define GODHAND_COM71_H

#include "godhand/cGameObj.h"

/* Bits of cOm71.flags (0x600). */
#define COM71_F_BIT2            0x4     /* set at the bet step (0x1EA32C); no known reader */
#define COM71_F_NO_NULL_SPEED   0x80    /* func_001B1E30 skips cObjBase_addNullSpeed */

typedef struct cOm71 {
    cGameObj base;
    char unk5B0[0x600 - 0x5B0];
    int flags;                          /* 0x600 COM71_F_* */
} cOm71;

/* Start motion table entry 0x10 (the wait motion). */
void cOm71_SetMotionWait(void *a0);
/* Start motion table entry 0x48 (the win motion on the result screen). */
void cOm71_SetMotion100(void *a0);
/* Start motion table entry 0x54 (the lose motion on the result screen). */
void cOm71_SetMotion102(void *a0);
/* Start motion table entry 0x14, running through entry 0x18 unless
 * D_00747A50 is 0x305. */
void cOm71_SetMotionRun(cOm71 *self);

#endif
