/* ee-2.9-991111 matched TU. */
#include "godhand/libgraph.h"

/* Sets xyoffset1 to (centerx, centery) less half the scissor area's size, in 1/16 pixels with y in
 * the high word. The size comes from the area's x1 and y1 alone, as if it started at (0, 0).
 * halfoff adds half a line (8) to y. */
__attribute__((section(".text.sceGsSetHalfOffset")))
void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff)
{
    long x;
    long y;

    /* The subtraction is a statement of its own, here and for x: as one expression with the
     * centre, 30 for 34 instructions. */
    y = centery;
    y -= (GS_SCISSOR_Y1(draw->scissor1) + 1) / 2;
    x = centerx;
    x -= (GS_SCISSOR_X1(draw->scissor1) + 1) / 2;
    draw->xyoffset1 = (x << 4) | (((y << 4) + (halfoff != 0 ? 8 : 0)) << 32);
}
