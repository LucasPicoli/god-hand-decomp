/* sf_atan.c -- float version of s_atan.c.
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
 *
 */

/* newlib fdlibm sf_atan.c -- atanf
 *
 * The tables are read from retail's rodata at the addresses retail itself uses:
 * D_0045EA08 (atanhi), D_0045EA18 (atanlo), D_0045EA28 (aT), so the TU emits no
 * .rodata of its own. `one` and `huge` are lui immediates in retail, so they are
 * plain literals. */
#include "godhand/globals.h"

extern float func_003A19D8(float x);		/* fabsf */

typedef union {
	float value;
	int word;
} ieee_float_shape_type_3A1648;

#define GET_FLOAT_WORD_3A1648(i,d)				\
do {								\
	ieee_float_shape_type_3A1648 gf_u;			\
	gf_u.value = (d);					\
	(i) = gf_u.word;					\
} while (0)

#define atanhi	D_0045EA08
#define atanlo	D_0045EA18
#define aT	D_0045EA28
#define one	((float)1.0)
#define huge	((float)1.0e30)

__attribute__((section(".text.func_003A1648")))
float func_003A1648(float x)
{
	float w, s1, s2, z;
	int ix, hx, id;

	GET_FLOAT_WORD_3A1648(hx, x);
	ix = hx & 0x7fffffff;
	if (ix >= 0x50800000) {			/* if |x| >= 2^34 */
		if (ix > 0x7f800000)
			return x + x;		/* NaN */
		if (hx > 0)
			return D_0045EA14 + D_0045EA24;
		else
			return -D_0045EA14 - D_0045EA24;
	}
	if (ix < 0x3ee00000) {			/* |x| < 0.4375 */
		if (ix < 0x31000000) {		/* |x| < 2^-29 */
			if (huge + x > one)
				return x;	/* raise inexact */
		}
		id = -1;
	} else {
		x = func_003A19D8(x);
		if (ix < 0x3f980000) {		/* |x| < 1.1875 */
			if (ix < 0x3f300000) {	/* 7/16 <= |x| < 11/16 */
				id = 0;
				x = ((float)2.0 * x - one) / ((float)2.0 + x);
			} else {		/* 11/16 <= |x| < 19/16 */
				id = 1;
				x = (x - one) / (x + one);
			}
		} else {
			if (ix < 0x401c0000) {	/* |x| < 2.4375 */
				id = 2;
				x = (x - (float)1.5) / (one + (float)1.5 * x);
			} else {		/* 2.4375 <= |x| < 2^66 */
				id = 3;
				x = -(float)1.0 / x;
			}
		}
	}
	z = x * x;
	w = z * z;
	s1 = z * (aT[0] + w * (aT[2] + w * (aT[4] + w * (aT[6] + w * (aT[8] + w * aT[10])))));
	s2 = w * (aT[1] + w * (aT[3] + w * (aT[5] + w * (aT[7] + w * aT[9]))));
	if (id < 0)
		return x - x * (s1 + s2);
	else {
		z = atanhi[id] - ((x * (s1 + s2) - atanlo[id]) - x);
		return (hx < 0) ? -z : z;
	}
}
