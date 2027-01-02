/* wf_exp.c -- float version of w_exp.c.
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

/* Retail reads FLT_MAX as a double from D_0045EA80 in its rodata; the unit's
 * extern_double setting names it, so the TU emits no copy of its own. */
#include "godhand/globals.h"
#include "godhand/newlibMath.h"
/* newlib fdlibm wf_exp.c -- expf */

extern float func_003A28F8(float x);			/* __ieee754_expf */
extern int finitef(float x);			/* finitef */
extern int *Obj0000_Get_D_003FA62C_3A4FB8(void);	/* __errno */
extern const double D_0045EA00;				/* HUGE_VAL */

__attribute__((section(".text.func_003A1C78")))
float func_003A1C78(float x)
{
	struct exception exc;
	float z;

	z = func_003A28F8(x);
	if (D_0045F024 == -1)
		return z;
	if (finitef(x)) {
		if (x > 88.7216796875f) {
			exc.type = 3;
			exc.name = D_0045EA78;
			exc.err = 0;
			exc.arg1 = exc.arg2 = (double)x;
			if (D_0045F024 == 0)
				exc.retval = 3.4028234663852886e+38;
			else
				exc.retval = D_0045EA00;
			if (D_0045F024 == 2)
				*Obj0000_Get_D_003FA62C_3A4FB8() = 34;
			else if (matherr(&exc) == 0)
				*Obj0000_Get_D_003FA62C_3A4FB8() = 34;
			if (exc.err != 0)
				*Obj0000_Get_D_003FA62C_3A4FB8() = exc.err;
			return (float)exc.retval;
		} else if (x < -103.97208404541016f) {
			exc.type = 4;
			exc.name = D_0045EA78;
			exc.err = 0;
			exc.arg1 = exc.arg2 = (double)x;
			exc.retval = 0.0;
			if (D_0045F024 == 2)
				*Obj0000_Get_D_003FA62C_3A4FB8() = 34;
			else if (matherr(&exc) == 0)
				*Obj0000_Get_D_003FA62C_3A4FB8() = 34;
			if (exc.err != 0)
				*Obj0000_Get_D_003FA62C_3A4FB8() = exc.err;
			return (float)exc.retval;
		}
	}
	return z;
}
