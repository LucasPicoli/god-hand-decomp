/* include/godhand/angle.h - heading helpers. */
#ifndef GODHAND_ANGLE_H
#define GODHAND_ANGLE_H

/* Magnitude of a signed angle. The result goes through the local r: the
 * in-place `if (x < 0) x = -x` and the ternary load 0.0 and negate in other
 * registers (func_00115310). */
static inline float absf(float x)
{
    float r;

    if (x < 0.0f) {
        r = -x;
    } else {
        r = x;
    }
    return r;
}

#endif
