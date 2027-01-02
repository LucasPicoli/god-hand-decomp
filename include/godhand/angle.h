/* include/godhand/angle.h - heading helpers. */
#ifndef GODHAND_ANGLE_H
#define GODHAND_ANGLE_H

#define DEG_TO_RAD  0.017453292f
#define RAD_TO_DEG  57.295776f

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

/* 1 when the direction from from to to, in the xz plane, is within max of heading cur
 * (002da2d0.c). Dest_ck__FPCffT0f. */
int Dest_ck(const float *from, float cur, const float *to, float max);

/* The turn from heading cur to the direction from from to to, in the xz plane, within +-pi. */
float func_002DA7A8(float *from, float *to, float cur);

#endif
