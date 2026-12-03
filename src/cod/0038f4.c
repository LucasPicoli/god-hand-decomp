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

/* newlib mprec Balloc — bignum allocator (ee-gcc 2.9-991111-01, the older
 * Sony/Cygnus cc1 the PS2 SDK used for its statically-linked newlib; emits
 * 64-bit `sd` callee-saves in 16-byte slots, which neither cygnus-2.96 nor
 * SN 2.95.3-136 reproduces).  Byte-matches retail 0x0038F4E8..0x0038F548.
 *
 * The _Bigint field widths below are chosen to reproduce retail's exact
 * field-zeroing stores (two `sh` + one `sw`); the trailing array begins at
 * the offset retail's allocation size implies (maxwds*4 + 0x14 header).
 */

#include "godhand/newlibMalloc.h"

typedef struct _Bigint {
    struct _Bigint *_next;
    int _k, _maxwds;
    short _sign, _wds;
    unsigned int _x[1];
} _Bigint;

__attribute__((section(".text.Balloc")))
_Bigint * Balloc(int k) {
    int x, m;
    _Bigint *rv;
    x = (k > 2) ? k : 3;
    m = 1 << x;
    rv = (_Bigint *) func_003A7C70(sizeof(_Bigint) + m * sizeof(int));
    rv->_k = x;
    rv->_maxwds = m;
    rv->_x[0] = 0;
    rv->_sign = rv->_wds = 0;
    return rv;
}
