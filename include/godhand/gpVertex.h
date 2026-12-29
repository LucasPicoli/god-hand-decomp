/* include/godhand/gpVertex.h - the two vertex steps of the Gp quad builders
 * (Gp_draw_polyFT4, Gp_draw_polyG4). */
#ifndef GODHAND_GPVERTEX_H
#define GODHAND_GPVERTEX_H

#include "godhand/sceVu0.h"

/* The two helpers: with the libvu0 calls written in the builders' loops, the compiler walks a
 * pointer through the output array where retail adds i * 16 to a kept base (0x15BF3C and 0x15BF90,
 * 0x15CE1C and 0x15CE70): 452 instructions for 455, and 270 for 274. */

/* Projects one vertex to GS coordinates through the matrix. */
static __inline__ void gpProject(int *dst, float (*mtx)[4], float *src)
{
    sceVu0RotTransPers(dst, mtx, src, 0);
}

/* Converts one vertex that is already a screen position to GS fixed point. */
static __inline__ void gpToFixed(int *dst, float *src)
{
    sceVu0FTOI4Vector(dst, src);
}

#endif /* GODHAND_GPVERTEX_H */
