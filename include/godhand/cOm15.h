/* include/godhand/cOm15.h - cOm15 (type string at 0x4243D8), a cOmBase object that mode 0 can make
 * fade out, by the flag bits of the hit it takes.
 *
 * cOmBase_tickModeTableC runs its four modes from D_00424308: 0 waits for a hit (func_00192588), 1
 * waits 15 frames and goes back to 0 (func_001926A0), 2 plays an effect and a sound, switches the
 * object off and fades it (func_00192700), and 3 releases it (cOmBase_dieCommon).
 * Offsets are exact; unknown spans stay unkNNN. The record is at least 0x608 bytes; its real size
 * isn't known.
 */
#ifndef GODHAND_COM15_H
#define GODHAND_COM15_H

#include "godhand/cDamageUnit.h"
#include "godhand/cOmBase.h"

/* Bits of bodyHit->hitFlags mode 0 tests. func_001FCF20 sets only bits 0 and 1 on a hit (0x1FD100);
 * what sets these isn't known, so they are named after what mode 0 does with them. */
#define COM15_TAKE_BIT_REACT   2        /* go to mode 1, or 2 with COM15_TAKE_BIT_STRONG */
#define COM15_TAKE_BIT_CHANCE  3        /* go to mode 2 or 1 at random */
#define COM15_TAKE_BIT_STRONG  6

#define COM15_VANISH_CHANCE  0.8f       /* COM15_TAKE_BIT_CHANCE's chance of mode 2 */

#define COM15_MODE_WAIT     1           /* 15 frames, then mode 0 (0x1926BC, 0x1926EC) */
#define COM15_MODE_VANISH   2           /* fades out, then mode 3 (0x192748) */
#define COM15_MODE_RELEASE  3           /* released (cOmBase_dieCommon) */

typedef struct cOm15 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x20];
    short modeTimer;                    /* 0x600 frames left in mode 1 or a step of mode 2 */
    short timer;                        /* 0x602 counted down by the tick (0x192488) */
    cDamageTake *bodyHit;               /* 0x604 */
} cOm15;

typedef char cOm15_chk_modeTimer[((int)&((cOm15 *)0)->modeTimer == 0x600) ? 1 : -1];
typedef char cOm15_chk_timer[((int)&((cOm15 *)0)->timer == 0x602) ? 1 : -1];
typedef char cOm15_chk_bodyHit[((int)&((cOm15 *)0)->bodyHit == 0x604) ? 1 : -1];

/* Mode 0: react to the bits of bodyHit's hitFlags. */
void func_00192588(cOm15 *self);
/* Switch bodyHit off if there is one, hide the meshes of layer 0, show those of layer 0x40, set
 * display bit 13 on those of layers 0 and 0x80, and set bit 13 of objFlags. */
void cOmDamaged_switchOff(cOm15 *self);

#endif
