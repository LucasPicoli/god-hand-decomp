/* include/godhand/cSpline.h - cSpline, a cubic curve through four points.
 *
 * setBasePoint turns four control points into the four coefficient vectors
 * of the cubic (the basis matrix D_003C3560 applied to each coordinate).
 * getPoint evaluates it at t with Horner's rule, three scale-and-add steps.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_CSPLINE_H
#define GODHAND_CSPLINE_H

#include "godhand/cOmBase.h"

typedef struct cSpline {
    cVec coef[4];                       /* 0x00 constant, t, t*t and t*t*t terms */
} cSpline;

typedef char cSpline_size_check[(sizeof(cSpline) == 0x40) ? 1 : -1];

/* A Hermite curve: num points, each with its tangent. */
typedef struct cHermiteCurve {
    cVec *point;                        /* 0x0 */
    cVec *tangent;                      /* 0x4 */
    unsigned int num;                   /* 0x8 */
} cHermiteCurve;

typedef char cHermiteCurve_size_check[(sizeof(cHermiteCurve) == 0xC) ? 1 : -1];

/* (0, 0, 0, 1) */
extern cVec D_003BD880;

/* *ret = the curve c at t (001646c0.cc). Returns ret. */
cVec *func_001646C0(cVec *ret, cHermiteCurve *c, float t);

#endif
