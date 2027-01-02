/* include/godhand/lineGeom.h - the point, line and triangle helpers at
 * 0x1563F0..0x156BE8, and the half-float conversions before them.
 *
 * Types come from retail's mangled names where it has them (F32toF16__Ff,
 * F16toF32__FUs, LengthPositionToGivenLine__FRC4cVecN20P15LenPosLineReslt,
 * chack_point_line__FRC4cVecN20); a C++ reference is a pointer here. The
 * func_ helpers have no retail name and take the types their bodies use.
 */
#ifndef GODHAND_LINEGEOM_H
#define GODHAND_LINEGEOM_H

#include "godhand/cVecType.h"

/* LengthPositionToGivenLine's result: which part of the segment a-b is
 * nearest the point. */
typedef enum LenPosLineReslt {
    LENPOS_NEAR_A,                      /* 0 endpoint a, the nearer one */
    LENPOS_NEAR_B,                      /* 1 endpoint b, the nearer one */
    LENPOS_ACROSS                       /* 2 the distance across the segment */
} LenPosLineReslt;

/* f as a half float, rounding to nearest even and saturating large values. */
unsigned short F32toF16(float f);
/* The half float half as a float. */
float F16toF32(unsigned short half);
/* *out = e1 x (e1 x e2), e1 = b - a, e2 = c - a: the in-plane direction across
 * the edge a-b of triangle a, b, c; returns out. Byte for byte the same body as
 * Triangle_edgePerp (0x1569A0). */
cVec *func_001565A0(cVec *out, const cVec *a, const cVec *b, const cVec *c);
/* The distance from a0 to the segment a1-a2: the nearer endpoint's distance d
 * (*a3 LENPOS_NEAR_A or LENPOS_NEAR_B) when sqrt(|a2 - a1|^2 + d^2) is at most
 * either endpoint's distance, else the distance across the segment
 * (LENPOS_ACROSS). a3 may be 0. */
float LengthPositionToGivenLine(const cVec *a0, const cVec *a1, const cVec *a2,
                                LenPosLineReslt *a3);
/* Which side of the line a-b the point c lies on in the x,y plane: 1 left,
 * -1 right, 0 on the line. */
int chack_point_line(const cVec *a, const cVec *b, const cVec *c);
/* e1 x (e1 x e2), e1 = b - a, e2 = c - a: the in-plane direction across the edge a-b of
 * triangle a, b, c. This and func_00156BE8 return the vector by value: func_00156BE8 builds its
 * sum on the stack, then copies it to the address in $a0 (0x156D2C to 0x156D34). With an out
 * pointer, 9 words of func_002A74E0's 496 differ (0x2A7B60 to 0x2A7BA8). */
cVec Triangle_edgePerp(cVec *a, cVec *b, cVec *c);
/* The dot product of a0 - a2 with Triangle_edgePerp's direction, made unit. */
float func_00156AC0(cVec *a0, cVec *a1, cVec *a2);
/* a3 + unit(a4 - a3) * func_00156AC0(a1, a2, a3). */
cVec func_00156BE8(cVec *a1, cVec *a2, cVec *a3, const cVec *a4);
/* The nearest points of the segments a0-a1 and a2-a3, to *onA (0x1369D4) and *onB (0x136A34);
 * func_002ADC70 takes their difference (0x2ADD5C). The names are our guess. */
void func_00136640(cVec *a0, cVec *a1, cVec *a2, cVec *a3, cVec *onA, cVec *onB);
/* The distance from the point a2 to the segment a0-a1; the nearest point goes to *out when out
 * is not 0 (00157220.c). */
float GetDistCalcPointSegment(void *a0, void *a1, void *a2, float *out);

#endif /* GODHAND_LINEGEOM_H */
