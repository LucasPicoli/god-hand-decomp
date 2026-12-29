/* include/godhand/libm.h - the newlib float math wrappers the game calls. */
#ifndef GODHAND_LIBM_H
#define GODHAND_LIBM_H

/* Square root; __builtin_sqrtf gives the inline sqrt.s. */
float sqrtf(float x);

/* powf: x to the power y (newlib's wrapper; its error record names "powf"). */
float func_003A1F38(float x, float y);

#endif /* GODHAND_LIBM_H */
