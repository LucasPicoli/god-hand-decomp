/* include/godhand/fdlibm.h - newlib fdlibm.h's view of a double as its two words. */
#ifndef GODHAND_FDLIBM_H
#define GODHAND_FDLIBM_H

typedef union {
    double value;
    struct {
        unsigned int lsw;
        unsigned int msw;
    } parts;
    long bits;                          /* `long` is 64 bits here */
} ieee_double_shape_type;

#endif
