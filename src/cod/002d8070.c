/* sn-2.95.3-136 matched TU. */
#include "godhand/cWorldLight.h"
#include "godhand/fpu.h"

/* The world light's fog colour, each channel truncated and 0 when negative, packed as
 * r | g << 8 | b << 16 into *fogcol, and the fog level at depth in lightMtx[1].w: 255 (no fog)
 * at fogNear, 0 at fogFar, clamped to 0..255, and 255 when depth is not positive. */
__attribute__((section(".text.func_002D8070")))
void func_002D8070(cWorldLight *self, cVec *lightMtx, unsigned long *fogcol, float depth)
{
    unsigned int r, g, b;
    float range;
    float level;

    /* fpu_truncNonNeg written out at each call, on one float temporary: 65 for 75 instructions;
     * as f < 0.0f ? 0 : (int)f, 62 for 75. */
    r = fpu_truncNonNeg(self->fogColor[0]);
    g = fpu_truncNonNeg(self->fogColor[1]);
    b = fpu_truncNonNeg(self->fogColor[2]);
    /* (unsigned long): *fogcol is a 64-bit word (sd), and retail zero-extends each channel to 64
     * bits before the shifts (0x2D80EC to 0x2D8108); without the casts, 72 for 75 instructions;
     * with r, g and b declared unsigned long instead, 77 for 75. */
    *fogcol = (unsigned long)r | ((unsigned long)g << 8) | ((unsigned long)b << 16);
    if (depth > 0.0f) {
        range = self->fogFar - self->fogNear;
        level = (self->fogNear / range + 1.0f - depth / range) * 255.0f;
    } else {
        level = 255.0f;
    }
    if (level < 0.0f) {
        level = 0.0f;
    }
    if (level > 255.0f) {
        level = 255.0f;
    }
    lightMtx[1].w = level;
}
