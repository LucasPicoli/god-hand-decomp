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

/* newlib mprec — Bfree / Bcopy / Brealloc (TU 0038f5, ee-gcc 2.9-991111-01).
 * Shares one _Bigint fiction with field widths chosen to reproduce retail's
 * exact load/store widths (Bfree guards on a signed short @0xC; Bcopy short-
 * copies @0xE and word-copies on the int count @0x10). */

#include "godhand/newlibMalloc.h"

typedef struct _Bigint {
    struct _Bigint *_next;   /* 0x00 */
    int _k;                  /* 0x04 */
    int _maxwds;             /* 0x08 */
    short _sign;             /* 0x0C */
    unsigned short _hi;      /* 0x0E */
    int _wds;                /* 0x10 */
    unsigned int _x[1];      /* 0x14 */
} _Bigint;

extern _Bigint *Balloc(int k);

__attribute__((section(".text.Bfree_38F548")))
void Bfree_38F548(_Bigint *v) {
    if (v && !v->_sign)
        UpdateGlobalPtrWithParam_3A7CC0(v);
}

__attribute__((section(".text.Bcopy")))
void Bcopy(_Bigint *c, _Bigint *b) {
    unsigned int *dst = c->_x;
    unsigned int *src = b->_x;
    int i = b->_wds;
    c->_wds = i;
    c->_hi = b->_hi;
    for (--i; i >= 0; --i)
        *dst++ = *src++;
}

__attribute__((section(".text.Brealloc")))
_Bigint *Brealloc(_Bigint *b, int k) {
    _Bigint *rv;
    if (!b)
        return Balloc(k);
    if (b->_k >= k)
        return b;
    rv = Balloc(k);
    Bcopy(rv, b);
    Bfree_38F548(b);
    return rv;
}
