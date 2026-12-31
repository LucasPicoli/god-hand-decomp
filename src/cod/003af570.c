/****************************************************************
 *
 * The author of this software is David M. Gay.
 *
 * Copyright (c) 1991 by AT&T.
 *
 * Permission to use, copy, modify, and distribute this software for any
 * purpose without fee is hereby granted, provided that this entire notice
 * is included in all copies of any software which is or includes a copy
 * or modification of this software and in all copies of the supporting
 * documentation for such software.
 *
 * THIS SOFTWARE IS BEING PROVIDED "AS IS", WITHOUT ANY EXPRESS OR IMPLIED
 * WARRANTY.  IN PARTICULAR, NEITHER THE AUTHOR NOR AT&T MAKES ANY
 * REPRESENTATION OR WARRANTY OF ANY KIND CONCERNING THE MERCHANTABILITY
 * OF THIS SOFTWARE OR ITS FITNESS FOR ANY PARTICULAR PURPOSE.
 *
 ***************************************************************/

/* sn-2.95.3-136 matched TU. */
#include "godhand/newlibMprec.h"

/* newlib mprec __d2b (0x003AF570).  Double -> bignum. */

__attribute__((section(".text._d2b")))
_Bigint *_d2b(void *ptr, double _d, int *e, int *bits)
{
    _Bigint *b;
    int de, k, i;
    unsigned int *x, y, z;
    union double_union d;

    d.d = _d;
    b = _Balloc(ptr, 1);
    x = b->_x;
    z = d.i[1] & Frac_mask;
    d.i[1] &= 0x7fffffff;
    if ((de = (int)(d.i[1] >> Exp_shift)) != 0) {
        z |= Exp_msk1;
    }
    if ((y = d.i[0]) != 0) {
        if ((k = func_003AEBC0(&y)) != 0) {
            x[0] = y | (z << (32 - k));
            z >>= k;
        } else {
            x[0] = y;
        }
        i = b->_wds = (x[1] = z) ? 2 : 1;
    } else {
        k = func_003AEBC0(&z);
        x[0] = z;
        i = b->_wds = 1;
        k += 32;
    }
    if (de) {
        *e = de - Bias - (P - 1) + k;
        *bits = P - k;
    } else {
        *e = de - Bias - (P - 1) + 1 + k;
        *bits = 32 * i - func_003AEB38(x[i - 1]);
    }
    return b;
}
