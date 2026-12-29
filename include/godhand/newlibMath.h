/* include/godhand/newlibMath.h - newlib's float math functions that game code calls. */
#ifndef GODHAND_NEWLIBMATH_H
#define GODHAND_NEWLIBMATH_H

/* What matherr gets; newlib's math.h. */
struct exception {
    int type;                   /* 0x00 */
    char *name;                 /* 0x04 */
    double arg1;                /* 0x08 */
    double arg2;                /* 0x10 */
    double retval;              /* 0x18 */
    int err;                    /* 0x20 */
};
/* A caller's chance to replace a math function's error result. */
int matherr(struct exception *x);

/* asinf (0x3A1B78), as defined in 003a1b78.c. */
float func_003A1B78(float x);
/* log10 (0x3ADDA8), as defined in 003ad790.c. */
double sn_log10(double x);

#endif
