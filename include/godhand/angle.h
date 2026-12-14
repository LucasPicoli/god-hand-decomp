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

/* Bring the three angles p[0..2] (a rotation's x, y and z) back into range in
 * place, taking off whole turns as Adjust_theta does for one angle (VU0).
 * Retail reads and writes all four words of p with lqc2/sqc2 (0x1F7DA0,
 * 0x1F7DE8), so p is 16-byte aligned and p[3] comes back unchanged. */
void Adjust_theta_vec(float *p);

#endif
