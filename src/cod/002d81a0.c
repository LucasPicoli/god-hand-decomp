/* sn-2.95.3-136 matched TU. */
#include "godhand/cWorldLight.h"
#include "godhand/fpu.h"

/* The fog colour packed into *fogcol as func_002D8070 packs it, and its fog level as a line over
 * depth: the offset, (near / (far - near) + 1) * 255, in lightMtx[0].w and the slope,
 * -255 / (far - near), in lightMtx[1].w. */
__attribute__((section(".text.func_002D81A0")))
void func_002D81A0(cWorldLight *self, cVec *lightMtx, unsigned long *fogcol)
{
    unsigned int r, g, b;

    /* fpu_truncNonNeg written out at each call, on one float temporary: 52 for 63 instructions;
     * as f < 0.0f ? 0 : (int)f, 49 for 63. */
    r = fpu_truncNonNeg(self->fogColor[0]);
    g = fpu_truncNonNeg(self->fogColor[1]);
    b = fpu_truncNonNeg(self->fogColor[2]);
    /* (unsigned long): *fogcol is a 64-bit word (sd), and retail zero-extends each channel to 64
     * bits before the shifts (0x2D821C to 0x2D8234); without the casts, 59 for 63 instructions;
     * with r, g and b declared unsigned long instead, 66 for 63. */
    *fogcol = (unsigned long)r | ((unsigned long)g << 8) | ((unsigned long)b << 16);
    lightMtx[0].w = (self->fogNear / (self->fogFar - self->fogNear) + 1.0f) * 255.0f;
    lightMtx[1].w = -255.0f / (self->fogFar - self->fogNear);
}
