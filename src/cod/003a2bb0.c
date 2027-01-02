/* ef_log.c -- float version of e_log.c.
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice 
 * is preserved.
 * ====================================================
 */

/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"

/* newlib fdlibm ef_log.c -- __ieee754_logf
 *
 * Every constant is a macro, as retail folds each into a lui and mtc1 immediate,
 * so the TU emits no .rodata. */



#define ln2_hi 6.9313812256e-01f
#define ln2_lo 9.0580006145e-06f
#define two25 3.355443200e+07f
#define Lg1 6.6666668653e-01f
#define Lg2 4.0000000596e-01f
#define Lg3 2.8571429849e-01f
#define Lg4 2.2222198546e-01f
#define Lg5 1.8183572590e-01f
#define Lg6 1.5313838422e-01f
#define Lg7 1.4798198640e-01f
#define zero 0.0f

typedef union {
    float value;
    unsigned int word;
} ieee_float_shape_type_3A2BB0;

#define GET_FLOAT_WORD_3A2BB0(i, d)        \
    do {                            \
        ieee_float_shape_type_3A2BB0 gf_u; \
        gf_u.value = (d);           \
        (i) = gf_u.word;            \
    } while (0)

#define SET_FLOAT_WORD_3A2BB0(d, i)        \
    do {                            \
        ieee_float_shape_type_3A2BB0 sf_u; \
        sf_u.word = (i);            \
        (d) = sf_u.value;           \
    } while (0)

__attribute__((section(".text.__ieee754_logf")))
float __ieee754_logf(float x) {
    float hfsq, f, s, z, R, w, t1, t2, dk;
    int k, ix, i, j;

    GET_FLOAT_WORD_3A2BB0(ix, x);

    k = 0;
    if (ix < 0x00800000) {
        if ((ix & 0x7FFFFFFF) == 0) return D_0045EB40;
        if (ix < 0) return (x - x) / zero;
        k -= 25;
        x *= two25;
        GET_FLOAT_WORD_3A2BB0(ix, x);
    }
    if (ix >= 0x7F800000) return x + x;
    k += (ix >> 23) - 127;
    ix &= 0x007FFFFF;
    i = (ix + (0x95F64 << 3)) & 0x800000;
    SET_FLOAT_WORD_3A2BB0(x, ix | (i ^ 0x3F800000));
    k += (i >> 23);
    f = x - (float)1.0;
    if ((0x007FFFFF & (15 + ix)) < 16) {
        if (f == zero) {
            if (k == 0) return zero;
            dk = (float)k;
            return dk * ln2_hi + dk * ln2_lo;
        }
        R = f * f * ((float)0.5 - (float)0.33333333333333333 * f);
        if (k == 0) return f - R;
        dk = (float)k;
        return dk * ln2_hi - ((R - dk * ln2_lo) - f);
    }
    s = f / ((float)2.0 + f);
    dk = (float)k;
    z = s * s;
    i = ix - (0x6147A << 3);
    w = z * z;
    j = (0x6B851 << 3) - ix;
    t1 = w * (Lg2 + w * (Lg4 + w * Lg6));
    t2 = z * (Lg1 + w * (Lg3 + w * (Lg5 + w * Lg7)));
    i |= j;
    R = t2 + t1;
    if (i > 0) {
        hfsq = (float)0.5 * f * f;
        if (k == 0) return f - (hfsq - s * (hfsq + R));
        return dk * ln2_hi - ((hfsq - (s * (hfsq + R) + dk * ln2_lo)) - f);
    } else {
        if (k == 0) return f - (s * (f - R));
        return dk * ln2_hi - ((s * (f - R) - dk * ln2_lo) - f);
    }
}
