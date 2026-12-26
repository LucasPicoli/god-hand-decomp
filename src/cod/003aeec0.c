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
#include "godhand/globals.h"

/* newlib mprec __pow5mult (0x003AEEC0). */
typedef struct _Bigint {
    struct _Bigint *_next;
    int _k;
    int _maxwds;
    int _sign;
    int _wds;
    unsigned int _x[1];
} _Bigint;

extern void _Bfree(void *ptr, _Bigint *v);
extern _Bigint *_multadd(void *ptr, _Bigint *b, int m, int a);  /* __multadd  */
extern _Bigint *_i2b(void *ptr, int i);                     /* __i2b      */
extern _Bigint *_multiply(void *ptr, _Bigint *a, _Bigint *b);    /* __multiply */

#define P5S(p) (*(_Bigint **)((char *)(p) + 0x48))

__attribute__((section(".text._pow5mult")))
_Bigint *_pow5mult(void *ptr, _Bigint *b, int k)
{
    _Bigint *b1, *p5, *p51;
    int i;

    if ((i = k & 3) != 0) {
        b = _multadd(ptr, b, D_0045FCD8[i - 1], 0);
    }
    if (!(k >>= 2)) {
        return b;
    }
    if (!(p5 = P5S(ptr))) {
        p5 = P5S(ptr) = _i2b(ptr, 625);
        p5->_next = 0;
    }
    for (;;) {
        if (k & 1) {
            b1 = _multiply(ptr, b, p5);
            _Bfree(ptr, b);
            b = b1;
        }
        if (!(k >>= 1)) {
            break;
        }
        if (!(p51 = p5->_next)) {
            p51 = p5->_next = _multiply(ptr, p5, p5);
            p51->_next = 0;
        }
        p5 = p51;
    }
    return b;
}
