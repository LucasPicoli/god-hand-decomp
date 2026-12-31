/* include/godhand/newlibMprec.h - newlib's multiple-precision integers for strtod and dtoa
 * (code at 0x3AE818 to 0x3AF7B0, tables at 0x45FC88).
 *
 * From newlib 1.9.0's libc/stdlib/mprec.h, for a little-endian IEEE target. Its notice:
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
 */
#ifndef GODHAND_NEWLIBMPREC_H
#define GODHAND_NEWLIBMPREC_H

/* An integer of _wds 32-bit words, lowest first. The words follow the header; _k says how many
 * there is room for, 1 << _k, and picks the free list the block goes back to. */
typedef struct _Bigint {
    struct _Bigint *_next;
    int _k;
    int _maxwds;
    int _sign;
    int _wds;
    unsigned int _x[1];
} _Bigint;

/* A double and its two words, the high one at 1. */
union double_union {
    double d;
    unsigned int i[2];
};
#define word0(x) (x.i[1])
#define word1(x) (x.i[0])

#define Exp_shift 20
#define Exp_msk1 0x100000
#define Exp_mask 0x7ff00000
#define P 53
#define Bias 1023
#define Ebits 11
#define Exp_1 0x3ff00000
#define Frac_mask 0xfffff

/* Store two halfwords, the high one first, and step to the next word. */
#define Storeinc(a,b,c) (((unsigned short *)a)[1] = (unsigned short)(b), \
                         ((unsigned short *)a)[0] = (unsigned short)(c), a++)

extern const union double_union D_0045FC88[];           /* __infinity */
extern const double D_0045FCE8[];                       /* __mprec_tens */
extern const double D_0045FDB0[];                       /* __mprec_bigtens */
extern const double D_0045FDD8[];                       /* __mprec_tinytens */

_Bigint *_Balloc(void *ptr, int k);
void _Bfree(void *ptr, _Bigint *v);
_Bigint *_multadd(void *ptr, _Bigint *b, int m, int a);
_Bigint *_s2b(void *ptr, const char *s, int nd0, int nd, unsigned int y9);
int func_003AEB38(unsigned int x);                      /* __hi0bits */
int func_003AEBC0(unsigned int *y);                     /* __lo0bits */
_Bigint *_i2b(void *ptr, int i);
_Bigint *_multiply(void *ptr, _Bigint *a, _Bigint *b);
_Bigint *_pow5mult(void *ptr, _Bigint *b, int k);
_Bigint *_lshift(void *ptr, _Bigint *b, int k);
int func_003AF118(_Bigint *a, _Bigint *b);              /* __mcmp */
_Bigint *__mdiff(void *ptr, _Bigint *a, _Bigint *b);
double _ulp(double x);
double _b2d(_Bigint *a, int *e);
_Bigint *_d2b(void *ptr, double d, int *e, int *bits);
double _ratio(_Bigint *a, _Bigint *b);

#endif /* GODHAND_NEWLIBMPREC_H */
