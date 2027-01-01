/* include/godhand/lensFlare.h - the lens flare's screen position and occlusion state and the
 * calls that mask GS interrupts while the Z buffer is read back for it. */
#ifndef GODHAND_LENSFLARE_H
#define GODHAND_LENSFLARE_H

#include "godhand/cVec.h"
#include "godhand/globals.h"

/* Horizontal sample offsets around the flare centre: -2, 2, -5, 5, -8, 7. */
typedef struct FlareTaps {
    signed char d[6];
} FlareTaps;

extern FlareTaps D_0044EC60;
extern cVec D_0061B660;                 /* the flare's screen position */
extern unsigned short D_0061B672;       /* its depth, to compare with the Z buffer */
extern unsigned short D_0061B680[16];   /* the Z values read back */

unsigned long Tramp_GsGetIMR_3964A0(void);
unsigned long func_00396008(unsigned long newMask);

/* Dim or brighten the flare by how much of it is covered (002f1758.c). */
void func_002F1758(void);

/* Nonzero when D_0061B670 is set (000000.c). */
int Obj0000_Get_Byte_D_0061B670(void);

#endif
