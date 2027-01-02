/* include/godhand/capVu0.h - the game's small VU0 vector helpers (0x1F7xxx).
 *
 * Each helper is a few VU0 macro instructions on 16-byte vectors; retail
 * calls them out of line. */
#ifndef GODHAND_CAPVU0_H
#define GODHAND_CAPVU0_H

#include "godhand/cOmBase.h"

/* The XZ-plane distance between the points a0 and a1 (001f7e80.c); retail's
 * capVu0MagnitudeXZ__FPCfT0. */
float capVu0MagnitudeXZ(const float *a0, const float *a1);
/* The squared XZ-plane distance between the points a0 and a1 (001f7eb0.c);
 * retail's capVu0MagnitudeSqXZ__FPCfT0. */
float capVu0MagnitudeSqXZ(const float *a0, const float *a1);

/* capVu0MagnitudeSqXZ on two cVecs. The helper is our guess: with &at.x written at the call,
 * func_0012A610 is 174 for 177 instructions. */
static __inline__ float distSqXZ(const cVec *a, const cVec *b)
{
    return capVu0MagnitudeSqXZ(&a->x, &b->x);
}

/* Length of v (x, y and z). */
float capVu0Length(const float *v);
/* Squared length of v (x, y and z). */
float capVu0LengthSq(void *v);
/* Length of v, with the root taken in place. The helper is our guess: func_001CD1A0 forms the
 * vector's address again for each use (0x1CD358, 0x1CD3C0, 0x1CD448); with the expression written
 * at the calls, 65 words differ (of 386). */
static __inline__ float cVec_length(cVec *v)
{
    return __builtin_sqrtf(capVu0LengthSq(v));
}

/* a0.xyz = a1.xyz + a2.xyz; a0.w = a1.w (001f7ed8.c). */
void capVu0AddVectorXYZ(void *a0, void *a1, void *a2);
/* Distance between the points a0 and a1 (x, y and z). */
float capVu0LengthAB(void *a0, void *a1);

/* Angle of (x, y) from the x axis, in radians. */
float capVu0Atan2(float y, float x);
/* Polynomial coefficients for capVu0Atan2, three quadwords (0x1F8254 to 0x1F825C). */
extern float D_0042C350[12];
/* Sine of x, in radians. */
float capVu0Sin(float x);
/* Cosine of x, in radians. */
float capVu0Cos(float x);
/* dst = mtx applied to v (x, y and z); dst may be v. */
void capVu0ApplyMatrixXYZ(cVec *dst, float *mtx, cVec *v);
/* Arc cosine of x, in radians. */
float capVu0Acos(float x);

#endif
