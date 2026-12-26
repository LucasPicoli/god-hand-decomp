/* ee-2.9-991111 matched TU. */
#include "godhand/libgraph.h"

/* Sets xyoffset1 to (centerx, centery) less half the scissor area's size, in 1/16 pixels with y in
 * the high word. The size comes from the area's x1 and y1 alone, as if it started at (0, 0).
 * halfoff adds half a line (8) to y. */
__attribute__((section(".text.sceGsSetHalfOffset")))
void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff)
{
    unsigned long scissor = draw->scissor1;
    long x;
    long y;
    long ofx;
    long top;
    long ofy;

    /* The subtraction is a statement of its own, here and for x: as one expression with the
     * centre, 30 for 34 instructions. */
    y = centery;
    /* (int), here and for x: retail works the size out in 32 bits (dsll32, dsra32 at
     * 0x39606C-0x396078); without the casts, 30 for 34 instructions. */
    y -= ((int)((scissor >> 48) & 0x7FF) + 1) / 2;
    top = y << 4;
    x = centerx;
    /* (int): as for y. */
    x -= ((int)((scissor >> 16) & 0x7FF) + 1) / 2;
    /* A local for the shifted x: with the shift in the last line, 32 words differ (of 34). */
    ofx = x << 4;
    if (halfoff != 0)
        ofy = (top + 8) << 32;
    else
        ofy = top << 32;
    draw->xyoffset1 = ofx | ofy;
}
