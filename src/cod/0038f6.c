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

/* newlib mprec multadd (TU 0038f6, ee-gcc 2.9-991111-01).  Pack_32 mul-add:
 * b = b*m + a, growing via Brealloc when the carry overflows _maxwds. */

typedef struct _Bigint {
    struct _Bigint *_next;   /* 0x00 */
    int _k;                  /* 0x04 */
    int _maxwds;             /* 0x08 */
    int _sign;               /* 0x0C */
    int _wds;                /* 0x10 */
    unsigned int _x[1];      /* 0x14 */
} _Bigint;

extern _Bigint *Brealloc(_Bigint *b, int k);

__attribute__((section(".text.multadd")))
_Bigint *multadd(_Bigint *b, int m, int a) {
    int i, wds;
    unsigned int *x;
    unsigned int y, z, carry;

    wds = b->_wds;
    x = b->_x;
    i = 0;
    carry = a;
    do {
        y = (*x & 0xffff) * m + carry;
        z = (*x >> 16) * m + (y >> 16);
        carry = z >> 16;
        *x++ = (z << 16) + (y & 0xffff);
    } while (++i < wds);
    if (carry) {
        if (wds >= b->_maxwds) {
            b = Brealloc(b, b->_k + 1);
        }
        b->_x[wds++] = carry;
        b->_wds = wds;
    }
    return b;
}
