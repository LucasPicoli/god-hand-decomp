/* ee-2.9-991111 matched TU. */
#include "godhand/fpBit.h"

extern void __unpack_d(double *a0, fp_number_type *a1);

__attribute__((section(".text.dpsub")))
int dpsub(double a0, double a1) {
    fp_number_type bufA;
    fp_number_type bufB;
    fp_number_type bufC;
    __unpack_d(&a0, &bufA);
    __unpack_d(&a1, &bufB);
    bufB.sign ^= 1;
    return __pack_d(_fpadd_parts(&bufA, &bufB, &bufC));
}
