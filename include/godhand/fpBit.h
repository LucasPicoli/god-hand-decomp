/* include/godhand/fpBit.h - the unpacked double of libgcc's soft float (gcc fp-bit.c). */
#ifndef GODHAND_FPBIT_H
#define GODHAND_FPBIT_H

typedef enum {
    CLASS_SNAN,
    CLASS_QNAN,
    CLASS_ZERO,
    CLASS_NUMBER,
    CLASS_INFINITY
} fp_class_type;

/* What __unpack_d fills. */
typedef struct {
    fp_class_type class;        /* 0x00 */
    unsigned int sign;          /* 0x04 */
    int normal_exp;             /* 0x08 */
    union {
        unsigned long long ll;
        unsigned int l[2];
    } fraction;                 /* 0x10 */
} fp_number_type;               /* 0x18 */

#endif
