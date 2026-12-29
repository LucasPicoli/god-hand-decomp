/* ee-2.9-991111 matched TU. */
/* 0x003960D0, 136 bytes, libgraph: sceGsSetHalfOffset for drawing context 2: set xyoffset2 to the
 * centre less half the scissor size. */

#include "godhand/libgraph.h"

/* The size comes from the scissor area's x1 and y1 alone, as if it started at (0, 0). The result is
 * in 1/16 pixels with y in the high word; halfoff adds half a line (8) to y. */
__attribute__((section(".text.func_003960D0")))
void func_003960D0(sceGsDrawEnv2 *draw, short centerx, short centery, short halfoff)
{
    long x;
    long y;

    /* The subtraction is a statement of its own, here and for x: as one expression with the
     * centre, 30 for 34 instructions. */
    y = centery;
    y -= (GS_SCISSOR_Y1(draw->scissor2) + 1) / 2;
    x = centerx;
    x -= (GS_SCISSOR_X1(draw->scissor2) + 1) / 2;
    draw->xyoffset2 = (x << 4) | (((y << 4) + (halfoff != 0 ? 8 : 0)) << 32);
}
